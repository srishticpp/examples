// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Stream stdin, stdout, and stderr for one command. The two output streams are
// drained concurrently so either peer stream can apply bounded backpressure
// without blocking the other.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exceptions.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/OutputStream.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"
#include "com/srishticpp/ssh/client/SshClient.hpp"
#include "com/srishticpp/ssh/client/SshClientBuilder.hpp"
#include "com/srishticpp/ssh/client/SshCommand.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ssh;
using namespace com::srishticpp::ssh::client;

namespace com::example::sshclient::commands {

/// Runnable example: Stream stdin, stdout, and stderr for one command. The two output streams are.
class SshStreamCommandDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host     = System::getEnv("SRISHTI_SSH_DEMO_HOST"_s);
      const String user     = System::getEnv("SRISHTI_SSH_DEMO_USER"_s);
      const String password = System::getEnv("SRISHTI_SSH_DEMO_PASSWORD"_s);

      if (host.isNull() || user.isNull() || password.isNull()) {
         System::out.println(
            "Set SRISHTI_SSH_DEMO_HOST/_USER/_PASSWORD to run this example."_s);
         return;
      }
      const String portText  = System::getEnv("SRISHTI_SSH_DEMO_PORT"_s);
      const String inputText = System::getEnv("SRISHTI_SSH_DEMO_INPUT"_s);

      try {
         const SshClient client = SshClient::newBuilder()
                                  .host(host)
                                  .port(portText.isNull()
                                           ? 22_si : Integer::parseInt(portText))
                                  .username(user)
                                  .password(SshSecret::of(password))
                                  .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                  .build();
         SshSession session = client.connect();
         SshCommand command = session.openCommand(
            "sh -c 'cat; printf streamed-error\\n >&2'"_s);
         SafePointer<InputStream> output = command.stdoutStream();
         SafePointer<InputStream> error  = command.stderrStream();
         String    outputText;
         String    errorText;
         Throwable outputFailure(null);
         Throwable errorFailure(null);
         // The command, streams, results, and failures outlive both joined
         // reader threads.
         SafePointer<Thread> outputReader = Thread::of([&]() {
               try {
                  outputText = readAll(output.get());
               } catch (const Throwable&) {
                  outputFailure = Exceptions::current();
               }
            });
         SafePointer<Thread> errorReader = Thread::of([&]() {
               try {
                  errorText = readAll(error.get());
               } catch (const Throwable&) {
                  errorFailure = Exceptions::current();
               }
            });

         outputReader->start();
         errorReader->start();
         command.stdinStream()->write(
            (inputText.isNull() ? "hello through stdin\n"_s : inputText)
            .getBytes());
         command.sendEof();
         outputReader->join();
         errorReader->join();
         if (!outputFailure.isNull()) {
            outputFailure.rethrow();
         }
         if (!errorFailure.isNull()) {
            errorFailure.rethrow();
         }
         const sint exitCode = command.waitFor();

         System::out.print(outputText);
         System::err.print(errorText);
         System::out.println("remote exit code: "_s +
                             String::valueOf(exitCode));
         command.close();
         session.close();
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }

private:
   static String readAll(InputStream& input) {
      StringBuilder text;
      sint          value;

      while ((value = input.read()) >= 0_si) {
         text.append(static_cast<schar>(value));
      }
      return(text.toString());
   }
};
} // namespace com::example::sshclient::commands

SRISHTI_MAIN(com::example::sshclient::commands::SshStreamCommandDemo)
