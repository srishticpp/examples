// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SFTP client: connect, inspect, and list a remote directory.
//
// SftpClient is immutable and thread-safe; every connect() opens an
// independent SSH connection with its own SFTP channel and hands back an
// SftpSession. A session closes explicitly with close() and automatically
// when its exclusive handle is destroyed.
//
// Host keys are verified against an OpenSSH known_hosts file. STRICT (the
// default) requires the host to already be recorded; this demo uses
// ACCEPT_NEW so a first run against a fresh server records the key, while a
// CHANGED key is still always rejected.
//
// This demo needs a live SFTP server. Configure it via environment variables
// and it exits gracefully when they are unset:
//   SRISHTI_SFTP_DEMO_HOST / _PORT / _USER / _PASS / _KEY / _DIR
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpClient.hpp"
#include "com/srishticpp/sftp/SftpException.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/ssh/SshException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::io::File;
using com::srishticpp::ssh::SshException;

namespace com::example::sftpclient::connection {

/// Runnable example: connect, inspect, and list a remote directory.
class QuickStartDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_SFTP_DEMO_HOST"_s);
      const String user = System::getEnv("SRISHTI_SFTP_DEMO_USER"_s);
      const String pass = System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s);
      const String key  = System::getEnv("SRISHTI_SFTP_DEMO_KEY"_s);

      if (host.isNull() || user.isNull() || (pass.isNull() && key.isNull())) {
         System::out.println("Set SRISHTI_SFTP_DEMO_HOST, SRISHTI_SFTP_DEMO_USER, and"_s);
         System::out.println("SRISHTI_SFTP_DEMO_PASS (or _KEY) to point this demo at an"_s);
         System::out.println("SFTP server. Optional: _PORT (22), _DIR (.). Exiting."_s);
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
                                  // ACCEPT_NEW records an unknown host but
                                  // still refuses a CHANGED key.
                                  .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                  .connectTimeout(Duration::ofSeconds(10_sl))
                                  // operationTimeout bounds time WITHOUT
                                  // progress — not a whole large transfer.
                                  .operationTimeout(Duration::ofSeconds(30_sl));

      // Credentials live in a move-only, zeroizing SshSecret and never reach a log,
      // an exception, or toString().
      if (key.isNull()) {
         builder.password(SshSecret::of(System::getEnv("SRISHTI_SFTP_DEMO_PASS"_s)));
      } else {
         builder.privateKey(File(key));
      }

      const SftpClient client = builder.build();

      System::out.println("client: "_s + client.toString());

      try {
         SftpSession session = client.connect();

         System::out.formatln(
            "connected; canonical path of {} is {}"_s,
            remoteDir.value(), session.canonicalize(remoteDir).value());

         const ArrayList<SftpDirectoryEntry> entries = session.list(remoteDir);

         System::out.formatln("listing ({} entries; never '.' or '..'):"_s, entries.size());
         for (sint i = 0_si; i < entries.size(); ++i) {
            const SftpDirectoryEntry entry      = entries.get(i);
            const SftpFileAttributes attributes = entry.attributes();
            const String             kind       = attributes.isDirectory() ? "dir "_s
                                : attributes.isSymbolicLink() ? "link"_s : "file"_s;
            const String size = attributes.size() >= 0_sl
                                ? String::valueOf(attributes.size()) : "?"_s;

            System::out.formatln("  {}  {}\t{}"_s, kind, size, entry.name());
         }
         session.close();
      } catch (const SftpException& failure) {
         // Protocol failures retain their operation and remote-path context.
         System::out.println("sftp failed: "_s + failure.getMessage());
         System::out.println("  operation: "_s + failure.operation());
      } catch (const SshException& failure) {
         System::out.println("ssh transport failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sftpclient::connection

SRISHTI_MAIN(com::example::sftpclient::connection::QuickStartDemo)
