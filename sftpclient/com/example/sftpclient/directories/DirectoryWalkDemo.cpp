// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SFTP client: streaming directory traversal and remote file ops.
//
// list() materializes a whole directory into an ArrayList;
// openDirectoryStream() streams it entry by entry, which is what very large
// directories want.
// Neither ever returns "." or "..".
//
// Remote paths are SftpPath values sent VERBATIM: the client
// never normalizes them, never removes "..", never collapses separators, and
// there is no mutable working directory. What you pass is what the server
// sees.
//
// Streams (openInputStream/openOutputStream) own only their own remote file
// handle: closing one leaves the session usable. Closing the session first
// closes any handles still outstanding.
//
// This demo needs a live SFTP server (see ../connection/QuickStartDemo.cpp for the
// environment variables) and exits gracefully when it is not configured.
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpClient.hpp"
#include "com/srishticpp/sftp/SftpException.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/ssh/SshException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;
using com::srishticpp::io::File;
using com::srishticpp::ssh::SshException;

namespace com::example::sftpclient::directories {

/// Runnable example: streaming directory traversal and remote file ops.
class DirectoryWalkDemo {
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
         SftpSession    session   = client.connect();
         const SftpPath workspace = remoteDir.resolve("srishti-walk-demo"_s);

         // mkdirs() creates every missing component and tolerates
         // the ones that already exist.
         const SftpPath reports = workspace.resolve("reports/2026"_s);

         session.mkdirs(reports);
         System::out.println("created "_s + reports.value());

         // Write three files through an output stream. The stream owns only
         // its remote handle — closing it keeps the session open.
         for (sint i = 0_si; i < 3_si; ++i) {
            const SftpPath            path = reports.resolve(String::format("report-{}.csv"_s, i));
            SafePointer<OutputStream> out  = session.openOutputStream(path);

            out->write(("id,value\n"_s + String::valueOf(i) + ",42\n"_s).getBytes());
            out->flush();
            out->close();
         }

         // A UTF-8 name goes over the wire unchanged.
         SafePointer<OutputStream> utf8 =
            session.openOutputStream(workspace.resolve("données.txt"_s));

         utf8->write("unicode payload\n"_s.getBytes());
         utf8->flush();
         utf8->close();

         // Streaming traversal: hasNext()/next() pull one entry at a time
         // rather than building the whole listing in memory.
         System::out.println("streaming "_s + reports.value() + ":"_s);

         SftpDirectoryStream entries = session.openDirectoryStream(reports);

         while (entries.hasNext()) {
            const SftpDirectoryEntry entry = entries.next();

            System::out.formatln(
               "  {}  {} bytes  {}"_s,
               entry.name(), entry.attributes().size(), entry.attributes().permissions().toString());
         }
         entries.close();

         // Read one back through an input stream.
         const SftpPath           first = reports.resolve("report-0.csv"_s);
         SafePointer<InputStream> in    = session.openInputStream(first);
         // Room for one chunk, refilled from the front each time.
         const sint           capacity = 4096_si;
         DynamicArray<subyte> buffer(capacity);
         StringBuilder        contents;

         for (;;) {
            const sint got = in->read(buffer, 0_si, capacity);

            if (got <= 0_si) {
               break;
            }
            contents.append(String(buffer, 0_si, got, Charset::UTF_8));
         }
         in->close();
         System::out.println("contents of report-0.csv: "_s + contents.toString().trim());

         // Metadata: rename, permissions, symlink.
         const SftpPath renamed = reports.resolve("renamed.csv"_s);
         const SftpPath latest  = workspace.resolve("latest.csv"_s);

         session.rename(first, renamed);
         session.setPermissions(renamed,
                                SftpPermissions::ofMode(0640_si));
         session.symbolicLink(renamed, latest);

         System::out.println("latest.csv -> "_s +
                             session.readLink(latest).value());
         // lstat sees the link itself; stat follows it.
         System::out.println("  lstat says symlink? "_s +
                             (session.lstat(latest).isSymbolicLink()
                              ? "yes"_s : "no"_s));
         System::out.println("  stat  says regular? "_s +
                             (session.stat(latest).isRegularFile()
                              ? "yes"_s : "no"_s));

         cleanUp(session, workspace);
         session.close();
      } catch (const SftpException& failure) {
         System::out.println("sftp failed: "_s + failure.getMessage());
      } catch (const SshException& failure) {
         System::out.println("ssh transport failed: "_s + failure.getMessage());
      }
   }

private:
   /** Removes the demo workspace: files first, then the directories. */
   static void cleanUp(SftpSession& session, const SftpPath& workspace) {
      const SftpPath reports = workspace.resolve("reports/2026"_s);

      removeChildren(session, reports);
      session.removeDirectory(reports);
      session.removeDirectory(workspace.resolve("reports"_s));
      removeChildren(session, workspace);
      session.removeDirectory(workspace);
      System::out.println("removed "_s + workspace.value());
   }

   static void removeChildren(SftpSession& session, const SftpPath& directory) {
      SftpDirectoryStream entries = session.openDirectoryStream(directory);

      while (entries.hasNext()) {
         const SftpDirectoryEntry entry = entries.next();

         if (!entry.attributes().isDirectory()) {
            session.remove(entry.path());
         }
      }
      entries.close();
   }
};
} // namespace com::example::sftpclient::directories

SRISHTI_MAIN(com::example::sftpclient::directories::DirectoryWalkDemo)
