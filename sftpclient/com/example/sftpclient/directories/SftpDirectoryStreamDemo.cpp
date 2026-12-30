// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Iterate a remote directory without materializing its complete listing.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpClient.hpp"
#include "com/srishticpp/sftp/SftpClientBuilder.hpp"
#include "com/srishticpp/sftp/SftpDirectoryEntry.hpp"
#include "com/srishticpp/sftp/SftpDirectoryStream.hpp"
#include "com/srishticpp/sftp/SftpException.hpp"
#include "com/srishticpp/sftp/SftpFileAttributes.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;
using namespace com::srishticpp::ssh;

namespace com::example::sftpclient::directories {

/// Runnable example: Iterate a remote directory without materializing its complete listing.
class SftpDirectoryStreamDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host     = System::getEnv("SRISHTI_SFTP_DEMO_HOST"_s);
      const String user     = System::getEnv("SRISHTI_SFTP_DEMO_USER"_s);
      const String password = System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s);

      if (host.isNull() || user.isNull() || password.isNull()) {
         System::out.println(
            "Set SRISHTI_SFTP_DEMO_HOST/_USER/_PASS to list a directory."_s);
         return;
      }
      const String portText            = System::getEnv("SRISHTI_SFTP_DEMO_PORT"_s);
      const String configuredDirectory =
         System::getEnv("SRISHTI_SFTP_DEMO_DIRECTORY"_s);
      const SftpPath directory = SftpPath::of(
         configuredDirectory.isNull() ? "."_s : configuredDirectory);

      try {
         const SftpClient client = SftpClient::newBuilder()
                                   .host(host)
                                   .port(portText.isNull()
                                            ? 22_si : Integer::parseInt(portText))
                                   .username(user)
                                   .password(SshSecret::of(password))
                                   .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                   .build();
         SftpSession         session = client.connect();
         SftpDirectoryStream entries =
            session.openDirectoryStream(directory);

         while (entries.hasNext()) {
            const SftpDirectoryEntry entry      = entries.next();
            const SftpFileAttributes attributes = entry.attributes();

            System::out.formatln("{}\t{}"_s, entry.name(), attributes.size());
         }
         entries.close();
         session.close();
      } catch (const SftpException& failure) {
         System::err.println("SFTP failed: "_s + failure.getMessage());
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sftpclient::directories

SRISHTI_MAIN(com::example::sftpclient::directories::SftpDirectoryStreamDemo)
