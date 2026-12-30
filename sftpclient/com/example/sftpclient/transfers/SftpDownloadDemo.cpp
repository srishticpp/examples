// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Download one remote file with staged local replacement.
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpClient.hpp"
#include "com/srishticpp/sftp/SftpClientBuilder.hpp"
#include "com/srishticpp/sftp/SftpCommitMode.hpp"
#include "com/srishticpp/sftp/SftpConflictPolicy.hpp"
#include "com/srishticpp/sftp/SftpException.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/sftp/SftpTransferOptions.hpp"
#include "com/srishticpp/sftp/SftpTransferResult.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;
using namespace com::srishticpp::ssh;
using com::srishticpp::io::File;

namespace com::example::sftpclient::transfers {

/// Runnable example: Download one remote file with staged local replacement.
class SftpDownloadDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host     = System::getEnv("SRISHTI_SFTP_DEMO_HOST"_s);
      const String user     = System::getEnv("SRISHTI_SFTP_DEMO_USER"_s);
      const String password = System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s);
      const String remote   = System::getEnv("SRISHTI_SFTP_DEMO_REMOTE"_s);
      const String local    = System::getEnv("SRISHTI_SFTP_DEMO_LOCAL"_s);

      if (host.isNull() || user.isNull() || password.isNull() ||
          remote.isNull() || local.isNull()) {
         System::out.println(
            "Set SFTP demo HOST/USER/PASS/REMOTE/LOCAL to download."_s);
         return;
      }
      const String portText = System::getEnv("SRISHTI_SFTP_DEMO_PORT"_s);

      try {
         const SftpClient client = SftpClient::newBuilder()
                                   .host(host)
                                   .port(portText.isNull()
                                            ? 22_si : Integer::parseInt(portText))
                                   .username(user)
                                   .password(SshSecret::of(password))
                                   .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                   .build();
         SftpSession session             = client.connect();
         const SftpTransferResult result = session.download(
            SftpPath::of(remote), File(local),
            // FAIL refuses to replace a local file that exists; REPLACE asks for it.
            SftpTransferOptions()
            .setConflictPolicy(SftpConflictPolicy::FAIL)
            .setCommitMode(SftpCommitMode::STAGED));

         System::out.println("downloaded bytes: "_s +
                             String::valueOf(result.bytesTransferred()));
         session.close();
      } catch (const SftpException& failure) {
         System::err.println("SFTP failed: "_s + failure.getMessage());
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sftpclient::transfers

SRISHTI_MAIN(com::example::sftpclient::transfers::SftpDownloadDemo)
