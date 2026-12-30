// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Open a pseudo-terminal shell, send input, resize it, and drain both output
// streams concurrently.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"
#include "com/srishticpp/ssh/SshTerminalOptions.hpp"
#include "com/srishticpp/ssh/client/SshClient.hpp"
#include "com/srishticpp/ssh/client/SshClientBuilder.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"
#include "com/srishticpp/ssh/client/SshShell.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ssh;
using namespace com::srishticpp::ssh::client;

namespace com::example::sshclient::shell {

/// Runnable example: Open a pseudo-terminal shell, send input, resize it, and drain both output.
class SshInteractiveShellDemo {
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
      const String portText = System::getEnv("SRISHTI_SSH_DEMO_PORT"_s);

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
         SshShell   shell   = session.openShell(
            SshTerminalOptions::defaults().withDimensions(100_si, 30_si));
         SafePointer<InputStream> output = shell.output();
         SafePointer<InputStream> error  = shell.error();
         String outputText;
         String errorText;
         // The shell, streams, and result strings outlive both joined readers.
         SafePointer<Thread> outputReader = Thread::of(
            [&]() {
               outputText = readAll(output.get());
            });
         SafePointer<Thread> errorReader = Thread::of(
            [&]() {
               errorText = readAll(error.get());
            });

         outputReader->start();
         errorReader->start();
         shell.resize(120_si, 40_si);
         shell.input()->write(
            "printf 'interactive shell ready\\n'\nexit\n"_s.getBytes());
         shell.sendEof();
         outputReader->join();
         errorReader->join();
         System::out.print(outputText);
         System::err.print(errorText);
         shell.close();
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
} // namespace com::example::sshclient::shell

SRISHTI_MAIN(com::example::sshclient::shell::SshInteractiveShellDemo)
