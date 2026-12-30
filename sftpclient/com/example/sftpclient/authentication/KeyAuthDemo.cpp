// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SFTP client: key authentication and host-key verification.
//
// This is the configuration a batch job should ship with:
//   * private-key authentication (an encrypted key's passphrase comes from
//     the environment, never a literal in the source);
//   * STRICT host-key policy against a dedicated known_hosts file — the host
//     must already be recorded, and a CHANGED key always fails;
//
// Secrets live in move-only SshSecret storage: owned bytes are wiped on clear
// or destruction, and diagnostics never reveal their value.
//
// Get a server's fingerprint to pin with:
//   ssh-keyscan -p 22 files.example.com | ssh-keygen -lf -
//
// This demo needs a live SFTP server and exits gracefully when it is not
// configured:
//   SRISHTI_SFTP_DEMO_HOST / _PORT / _USER / _KEY / _KEY_PASSPHRASE
//   SRISHTI_SFTP_DEMO_KNOWN_HOSTS / _DIR
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/sftp/SftpClient.hpp"
#include "com/srishticpp/sftp/SftpSession.hpp"
#include "com/srishticpp/sftp/SftpPath.hpp"
#include "com/srishticpp/ssh/SshAuthenticationException.hpp"
#include "com/srishticpp/ssh/SshHostKeyException.hpp"

using com::srishticpp::io::File;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::sftp;
using namespace com::srishticpp::ssh;

namespace com::example::sftpclient::authentication {

/// Runnable example: key authentication and host-key verification.
class KeyAuthDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_SFTP_DEMO_HOST"_s);
      const String user = System::getEnv("SRISHTI_SFTP_DEMO_USER"_s);
      const String key  = System::getEnv("SRISHTI_SFTP_DEMO_KEY"_s);

      if (host.isNull() || user.isNull() || key.isNull()) {
         System::out.println("Set SRISHTI_SFTP_DEMO_HOST, SRISHTI_SFTP_DEMO_USER, and"_s);
         System::out.println("SRISHTI_SFTP_DEMO_KEY (a private key file) to run this demo."_s);
         System::out.println("Optional: _KEY_PASSPHRASE, _KNOWN_HOSTS,"_s);
         System::out.println("_PORT (22), _DIR (.). Exiting."_s);
         return;
      }

      const String   portText   = System::getEnv("SRISHTI_SFTP_DEMO_PORT"_s);
      const String   knownHosts = System::getEnv("SRISHTI_SFTP_DEMO_KNOWN_HOSTS"_s);
      const String   passphrase = System::getEnv("SRISHTI_SFTP_DEMO_KEY_PASSPHRASE"_s);
      const String   directory  = System::getEnv("SRISHTI_SFTP_DEMO_DIR"_s);
      const SftpPath remoteDir  = SftpPath::of(directory.isNull() ? "."_s : directory);

      SftpClientBuilder builder = SftpClient::newBuilder()
                                  .host(host)
                                  .port(portText.isNull() ? 22_si
                                                            : Integer::parseInt(portText))
                                  .username(user)
                                  // STRICT: the host must already be in
                                  // known_hosts. A missing file or an
                                  // unknown host is a failure, not a prompt.
                                  .hostKeyPolicy(SshHostKeyPolicy::STRICT)
                                  .connectTimeout(Duration::ofSeconds(10_sl))
                                  .authenticationTimeout(Duration::ofSeconds(10_sl))
                                  .operationTimeout(Duration::ofSeconds(30_sl))
                                  // Keepalives ride along with running
                                  // operations; an idle session sends none.
                                  .keepAliveInterval(Duration::ofSeconds(30_sl));

      // The passphrase is read straight from the environment into a zeroizing
      // secret. SshSecret cannot scrub the OS environment's own copy — only
      // the credential bytes it owns.
      if (passphrase.isNull()) {
         builder.privateKey(File(key));
      } else {
         builder.privateKey(
            File(key), SshSecret::of(passphrase));
      }

      // A dedicated known_hosts file keeps a batch job's trust store separate
      // from any interactive user's ~/.ssh. (On iOS and Android there is no
      // standard SSH home, so an explicit file is REQUIRED.)
      if (!knownHosts.isNull()) {
         builder.knownHostsFile(File(knownHosts));
      }
      const SftpClient client = builder.build();

      // toString() shows host, port, policy, and the auth KIND — never the
      // username, the key, or a secret.
      System::out.println("client: "_s + client.toString());

      const SshSecret secret = SshSecret::of("never-printed"_s);

      System::out.println("a secret renders as: "_s + secret.toString());

      try {
         SftpSession session = client.connect();

         System::out.println("authenticated with the private key; host key verified."_s);
         System::out.println("remote working directory: "_s +
                             session.canonicalize(remoteDir).value());
         session.close();
      } catch (const SshHostKeyException& failure) {
         // Unknown under STRICT or a CHANGED key refuses to connect rather
         // than trusting blindly.
         System::out.println("HOST KEY REJECTED: "_s + failure.getMessage());
      } catch (const SshAuthenticationException& failure) {
         // The message never contains the key or the passphrase.
         System::out.println("authentication failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::sftpclient::authentication

SRISHTI_MAIN(com::example::sftpclient::authentication::KeyAuthDemo)
