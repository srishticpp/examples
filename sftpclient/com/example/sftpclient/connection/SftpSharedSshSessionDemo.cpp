// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Open SFTP on a caller-owned SSH session. Closing the SFTP subsystem leaves
// the SSH session open and usable for another command.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpException.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/ssh/SshCommandResult.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"
#include "com/srishticpp/ssh/client/SshClient.hpp"
#include "com/srishticpp/ssh/client/SshClientBuilder.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;
using namespace com::srishticpp::ssh;
using namespace com::srishticpp::ssh::client;

namespace com::example::sftpclient::connection {

/// Runnable example: Open SFTP on a caller-owned SSH session. Closing the SFTP subsystem leaves.
class SftpSharedSshSessionDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host     = System::getEnv("SRISHTI_SFTP_DEMO_HOST"_s);
      const String user     = System::getEnv("SRISHTI_SFTP_DEMO_USER"_s);
      const String password = System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s);

      if (host.isNull() || user.isNull() || password.isNull()) {
         System::out.println(
            "Set SRISHTI_SFTP_DEMO_HOST/_USER/_PASS to run this example."_s);
         return;
      }
      const String portText       = System::getEnv("SRISHTI_SFTP_DEMO_PORT"_s);
      const String configuredPath =
         System::getEnv("SRISHTI_SFTP_DEMO_DIRECTORY"_s);

      try {
         const SshClient client = SshClient::newBuilder()
                                  .host(host)
                                  .port(portText.isNull()
                                           ? 22_si : Integer::parseInt(portText))
                                  .username(user)
                                  .password(SshSecret::of(password))
                                  .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                  .build();
         SshSession     sshSession  = client.connect();
         SftpSession    sftpSession = SftpSession::open(sshSession);
         const SftpPath path        = SftpPath::of(
            configuredPath.isNull() ? "."_s : configuredPath);

         System::out.println("canonical SFTP path: "_s +
                             sftpSession.canonicalize(path).value());
         sftpSession.close();

         const SshCommandResult result = sshSession.execute(
            "printf 'SSH remains open after SFTP close\\n'"_s);

         System::out.print(result.standardOutputText());
         sshSession.close();
      } catch (const SftpException& failure) {
         System::err.println("SFTP failed: "_s + failure.getMessage());
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sftpclient::connection

SRISHTI_MAIN(com::example::sftpclient::connection::SftpSharedSshSessionDemo)
