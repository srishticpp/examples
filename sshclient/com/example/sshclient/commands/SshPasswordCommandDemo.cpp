// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Execute one buffered command with password authentication.
//
// Required environment variables:
//   SRISHTI_SSH_DEMO_HOST, SRISHTI_SSH_DEMO_USER,
//   SRISHTI_SSH_DEMO_PASSWORD
// Optional: SRISHTI_SSH_DEMO_PORT (22), SRISHTI_SSH_DEMO_COMMAND (uname -a).
// Secrets come from the environment rather than source or command-line args.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/ssh/SshCommandResult.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"
#include "com/srishticpp/ssh/client/SshClient.hpp"
#include "com/srishticpp/ssh/client/SshClientBuilder.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ssh;
using namespace com::srishticpp::ssh::client;

namespace com::example::sshclient::commands {

/// Runnable example: Execute one buffered command with password authentication.
class SshPasswordCommandDemo {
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
      const String portText          = System::getEnv("SRISHTI_SSH_DEMO_PORT"_s);
      const String configuredCommand =
         System::getEnv("SRISHTI_SSH_DEMO_COMMAND"_s);
      const String command = configuredCommand.isNull()
         ? "uname -a"_s : configuredCommand;

      try {
         const SshClient client = SshClient::newBuilder()
                                  .host(host)
                                  .port(portText.isNull()
                                           ? 22_si : Integer::parseInt(portText))
                                  .username(user)
                                  .password(SshSecret::of(password))
                                  // ACCEPT_NEW records an unknown host but
                                  // still rejects a changed host key.
                                  .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                  .build();
         SshSession             session = client.connect();
         const SshCommandResult result  = session.execute(command);

         System::out.print(result.standardOutputText());
         System::err.print(result.standardErrorText());
         System::out.println("remote exit success: "_s +
                             (result.isSuccess() ? "yes"_s : "no"_s));
         session.close();
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sshclient::commands

SRISHTI_MAIN(com::example::sshclient::commands::SshPasswordCommandDemo)
