// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Connect to an internal SSH server through an authenticated jump-host
// session, then execute one command on the internal server.
//
// Required environment variables:
//   SRISHTI_SSH_DEMO_JUMP_HOST/_JUMP_USER/_JUMP_PASSWORD
//   SRISHTI_SSH_DEMO_HOST/_USER/_PASSWORD
// Optional: _JUMP_PORT (22), _PORT (22), _COMMAND (hostname).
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
#include "com/srishticpp/ssh/client/SshJumpHostProxy.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ssh;
using namespace com::srishticpp::ssh::client;

namespace com::example::sshclient::tunneling {

/// Runnable example: Connect to an internal SSH server through an authenticated jump-host.
class SshJumpHostDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String jumpHost =
         System::getEnv("SRISHTI_SSH_DEMO_JUMP_HOST"_s);
      const String jumpUser =
         System::getEnv("SRISHTI_SSH_DEMO_JUMP_USER"_s);
      const String jumpPassword =
         System::getEnv("SRISHTI_SSH_DEMO_JUMP_PASSWORD"_s);
      const String host     = System::getEnv("SRISHTI_SSH_DEMO_HOST"_s);
      const String user     = System::getEnv("SRISHTI_SSH_DEMO_USER"_s);
      const String password = System::getEnv("SRISHTI_SSH_DEMO_PASSWORD"_s);

      if (jumpHost.isNull() || jumpUser.isNull() || jumpPassword.isNull() ||
          host.isNull() || user.isNull() || password.isNull()) {
         System::out.println(
            "Set SSH demo JUMP_HOST/JUMP_USER/JUMP_PASSWORD and HOST/USER/PASSWORD."_s);
         return;
      }
      const String jumpPort =
         System::getEnv("SRISHTI_SSH_DEMO_JUMP_PORT"_s);
      const String port    = System::getEnv("SRISHTI_SSH_DEMO_PORT"_s);
      const String command = System::getEnv("SRISHTI_SSH_DEMO_COMMAND"_s);

      try {
         const SshClient jumpClient = SshClient::newBuilder()
                                      .host(jumpHost)
                                      .port(jumpPort.isNull()
                                               ? 22_si : Integer::parseInt(jumpPort))
                                      .username(jumpUser)
                                      .password(SshSecret::of(jumpPassword))
                                      .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                      .build();
         SshSession             jumpSession  = jumpClient.connect();
         const SshJumpHostProxy proxy        = SshJumpHostProxy::of(jumpSession);
         const SshClient        targetClient = SshClient::newBuilder()
                                               .host(host)
                                               .port(port.isNull()
                                                 ? 22_si : Integer::parseInt(port))
                                               .username(user)
                                               .password(SshSecret::of(password))
                                               .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                               .proxy(proxy)
                                               .build();
         SshSession             targetSession = targetClient.connect();
         const SshCommandResult result        = targetSession.execute(
            command.isNull() ? "hostname"_s : command);

         System::out.print(result.standardOutputText());
         System::err.print(result.standardErrorText());
         targetSession.close();
         jumpSession.close();
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sshclient::tunneling

SRISHTI_MAIN(com::example::sshclient::tunneling::SshJumpHostDemo)
