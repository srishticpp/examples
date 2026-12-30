// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Execute one command with private-key authentication and strict host-key
// verification.
//
// Required environment variables:
//   SRISHTI_SSH_DEMO_HOST, SRISHTI_SSH_DEMO_USER,
//   SRISHTI_SSH_DEMO_KEY, SRISHTI_SSH_DEMO_KNOWN_HOSTS
// Optional: SRISHTI_SSH_DEMO_KEY_PASSPHRASE, _PORT, _COMMAND.
#include "com/srishticpp/io/File.hpp"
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
using com::srishticpp::io::File;

namespace com::example::sshclient::commands {

/// Runnable example: Execute one command with private-key authentication and strict host-key.
class SshKeyCommandDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host       = System::getEnv("SRISHTI_SSH_DEMO_HOST"_s);
      const String user       = System::getEnv("SRISHTI_SSH_DEMO_USER"_s);
      const String key        = System::getEnv("SRISHTI_SSH_DEMO_KEY"_s);
      const String knownHosts =
         System::getEnv("SRISHTI_SSH_DEMO_KNOWN_HOSTS"_s);

      if (host.isNull() || user.isNull() || key.isNull() ||
          knownHosts.isNull()) {
         System::out.println(
            "Set SRISHTI_SSH_DEMO_HOST/_USER/_KEY/_KNOWN_HOSTS to run."_s);
         return;
      }
      const String portText   = System::getEnv("SRISHTI_SSH_DEMO_PORT"_s);
      const String command    = System::getEnv("SRISHTI_SSH_DEMO_COMMAND"_s);
      const String passphrase =
         System::getEnv("SRISHTI_SSH_DEMO_KEY_PASSPHRASE"_s);
      SshClientBuilder builder = SshClient::newBuilder()
                                 .host(host)
                                 .port(portText.isNull()
                                          ? 22_si : Integer::parseInt(portText))
                                 .username(user)
                                 .knownHostsFile(File(knownHosts))
                                 .hostKeyPolicy(SshHostKeyPolicy::STRICT);

      if (passphrase.isNull()) {
         builder.privateKey(File(key));
      } else {
         builder.privateKey(File(key), SshSecret::of(passphrase));
      }

      try {
         const SshClient        client  = builder.build();
         SshSession             session = client.connect();
         const SshCommandResult result  = session.execute(
            command.isNull() ? "id"_s : command);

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

SRISHTI_MAIN(com::example::sshclient::commands::SshKeyCommandDemo)
