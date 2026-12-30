// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SFTP client: transfers with progress, cancellation, and resume.
//
// upload()/download() are driven by SftpTransferOptions:
//   conflictPolicy  FAIL (default) | REPLACE | RESUME
//   commitMode      STAGED (default) | DIRECT
//
// STAGED writes to a hidden temporary sibling, verifies the size, and renames
// it over the destination — the temporary is removed if anything fails, so a
// reader never sees a half-written file. It is a *staged* rename, not a
// guaranteed-atomic one: SFTP rename flags are preferences a server may
// ignore (the client uses OpenSSH's posix-rename extension where available).
//
// RESUME continues at the destination's current size and therefore requires
// DIRECT — a randomly named staged temporary could not be found again by a
// later run. Resume guarantees size continuity, not content identity: SFTP
// has no universal checksum.
//
// The remote files live in a directory of the demo's own, under a name nothing
// else has, and only what the demo made is removed at the end.
//
// This demo needs a live SFTP server (see ../connection/QuickStartDemo.cpp for the
// environment variables) and exits gracefully when it is not configured.
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpClient.hpp"
#include "com/srishticpp/sftp/SftpException.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/sftp/SftpTransferCancelledException.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/util/UUID.hpp"

using com::srishticpp::ssh::SshException;
using com::srishticpp::util::UUID;
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;

namespace com::example::sftpclient::transfers {

/// Runnable example: transfers with progress, cancellation, and resume.
class UploadDownloadDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_SFTP_DEMO_HOST"_s);
      const String user = System::getEnv("SRISHTI_SFTP_DEMO_USER"_s);
      const String pass = System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s);
      const String key  = System::getEnv("SRISHTI_SFTP_DEMO_KEY"_s);

      if (host.isNull() || user.isNull() || (pass.isNull() && key.isNull())) {
         System::out.println("Set SRISHTI_SFTP_DEMO_HOST/_USER and _PASS (or _KEY) to run"_s);
         System::out.println("this demo. Optional: _PORT (22), _DIR (.). Exiting."_s);
         return;
      }

      const String   portText  = System::getEnv("SRISHTI_SFTP_DEMO_PORT"_s);
      const String   directory = System::getEnv("SRISHTI_SFTP_DEMO_DIR"_s);
      const SftpPath remoteDir = SftpPath::of(directory.isNull() ? "."_s : directory);

      SftpClientBuilder builder = SftpClient::newBuilder()
                                  .host(host)
                                  .port(portText.isNull() ? 22_si
                                                            : Integer::parseInt(portText))
                                  .username(user)
                                  .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW);

      if (key.isNull()) {
         builder.password(SshSecret::of(System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s)));
      } else {
         builder.privateKey(File(key));
      }

      const SftpClient client = builder.build();

      try {
         SftpSession session = client.connect();

         // A local payload to move: 512 KiB, so progress fires several times.
         const File           source = Files::createTempFile("srishti-sftp-demo"_s, ".bin"_s);
         DynamicArray<subyte> payloadBuffer(512_si * 1024_si);

         for (sint i = 0_si; i < (512_si * 1024_si); ++i) {
            payloadBuffer.add(static_cast<subyte>(i & 0xFF_si));
         }
         Array<subyte> payload = payloadBuffer.releaseAsArray();
         Files::write(source, payload);

         // mkdir() refuses a directory that exists, so this one is new. If the
         // demo fails later, it stays on the server under the name printed here.
         const SftpPath workspace = remoteDir.resolve("srishti-sftp-demo-"_s + UUID::randomUUID().toString());
         const SftpPath remote    = workspace.resolve("payload.bin"_s);
         const SftpPath cancelled = workspace.resolve("cancelled.bin"_s);

         session.mkdir(workspace);
         System::out.println("working in "_s + workspace.value());

         // --- Upload with progress ------------------------------------------
         // The listener returns CONTINUE or CANCEL; CANCEL removes the staged
         // temporary and raises SftpTransferCancelledException.
         const SftpProgressListener progress([](slong transferred,
                                                Optional<Long> total) {
                                             if (total.isPresent()) {
                                                const slong percent = transferred * 100_sl / total.get().longValue();

                                                System::out.formatln(
                                                   "  uploaded {} bytes ({}%)"_s,
                                                   transferred, percent);
                                             }
                                             return(SftpTransferAction::CONTINUE);
               });

         System::out.println("uploading (STAGED: temp sibling + verify + rename)..."_s);

         // FAIL, the default, refuses to replace a remote file that exists.
         const SftpTransferResult uploaded =
            session.upload(source, remote,
                           SftpTransferOptions()
                           .setConflictPolicy(SftpConflictPolicy::FAIL)
                           .setBufferSize(128_sl * 1024_sl)
                           .setProgressListener(progress));

         System::out.formatln(
            "uploaded {} bytes in {} ms"_s,
            uploaded.bytesTransferred(), uploaded.elapsed().toMillis());

         // --- Cancellation --------------------------------------------------
         // Cancelling mid-flight leaves NO partial file behind: the staged
         // temporary is removed and the destination is never touched.
         const SftpProgressListener cancelling([](slong transferred, Optional<Long>) {
                                               return(transferred > 64_sl * 1024_sl ? SftpTransferAction::CANCEL
                                                 : SftpTransferAction::CONTINUE);
               });

         try {
            session.upload(source, cancelled,
                           SftpTransferOptions()
                           .setBufferSize(32_sl * 1024_sl)
                           .setProgressListener(cancelling));
         } catch (const SftpTransferCancelledException&) {
            const sbool leftBehind = session.exists(cancelled);

            System::out.println("cancelled upload; destination exists? "_s +
                                (leftBehind ? "yes"_s : "no (cleaned up)"_s));
         }

         // --- Download, then resume an interrupted one -----------------------
         const File target = Files::createTempFile("srishti-sftp-back"_s, ".bin"_s);

         // REPLACE is safe here: the target is the empty file just created.
         const SftpTransferResult downloaded =
            session.download(remote, target,
                             SftpTransferOptions()
                             .setConflictPolicy(SftpConflictPolicy::REPLACE));

         System::out.formatln(
            "downloaded {} bytes to {}"_s,
            downloaded.bytesTransferred(), target.getPath());

         // Simulate an interrupted download: truncate the local copy, then
         // RESUME (which must run DIRECT) to fetch only the missing tail.
         DynamicArray<subyte> partialBuffer(100_si * 1024_si);

         for (sint i = 0_si; i < (100_si * 1024_si); ++i) {
            partialBuffer.add(payload[i]);
         }
         Array<subyte> partial = partialBuffer.releaseAsArray();
         Files::write(target, partial);

         const SftpTransferResult resumed =
            session.download(remote, target,
                             SftpTransferOptions()
                             .setConflictPolicy(SftpConflictPolicy::RESUME)
                             .setCommitMode(SftpCommitMode::DIRECT));

         System::out.formatln(
            "resumed from offset {}; fetched {} more bytes (total {})"_s,
            resumed.resumedFromOffset(), resumed.bytesTransferred(), target.length());

         // removeDirectory() refuses a directory that is not empty.
         session.remove(remote);
         session.removeDirectory(workspace);
         System::out.println("removed "_s + workspace.value());
         session.close();
         (void)source.deleteFile();
         (void)target.deleteFile();
      } catch (const SftpException& failure) {
         System::out.println("sftp failed: "_s + failure.getMessage());
      } catch (const SshException& failure) {
         System::out.println("ssh transport failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sftpclient::transfers

SRISHTI_MAIN(com::example::sftpclient::transfers::UploadDownloadDemo)
