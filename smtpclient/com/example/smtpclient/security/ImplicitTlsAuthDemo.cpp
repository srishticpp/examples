// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SMTP client: implicit TLS (SMTPS) with authentication.
//
// Two TLS modes exist:
//   START_TLS (default, port 587) — connect in plaintext, upgrade with the
//     STARTTLS command before credentials or content are sent; fails rather
//     than downgrading when the server does not offer it.
//   TLS (implicit, port 465)      — the TLS handshake happens immediately
//     on connect, like HTTPS. This demo uses that mode.
//
// Authentication: credentials() enables SASL auth; authentication() pins
// the mechanism (AUTO negotiates PLAIN, then LOGIN, from the server's
// post-TLS EHLO advertisement — a mechanism the server does not advertise
// is never attempted, and credentials are refused over PLAINTEXT at
// build() time). Server certificates are verified against the system trust
// store with hostname verification on by default; sslParameters() lets a
// private-CA deployment supply its own trust material.
//
// This demo needs a live SMTPS server. Configure it via environment
// variables and it exits gracefully when they are unset:
//   export SRISHTI_SMTP_DEMO_HOST=smtp.example.com
//   export SRISHTI_SMTP_DEMO_PORT=465            # optional (465 is the default for TLS)
//   export SRISHTI_SMTP_DEMO_USER=sender@example.com
//   export SRISHTI_SMTP_DEMO_PASS=secret
//   export SRISHTI_SMTP_DEMO_FROM=sender@example.com
//   export SRISHTI_SMTP_DEMO_TO=recipient@example.com
//   export SRISHTI_SMTP_DEMO_CA_PEM=/path/to/ca.pem   # optional: private CA
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/FileInputStream.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mail/EmailAddress.hpp"
#include "com/srishticpp/mail/EmailMessage.hpp"
#include "com/srishticpp/mail/smtp/SmtpAuthenticationException.hpp"
#include "com/srishticpp/mail/smtp/SmtpClient.hpp"
#include "com/srishticpp/mail/smtp/SmtpTlsException.hpp"
#include "com/srishticpp/net/ssl/SSLParameters.hpp"
#include "com/srishticpp/security/Certificate.hpp"

using com::srishticpp::net::ssl::SSLParameters;
using com::srishticpp::security::Certificate;
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail::smtp;
using namespace com::srishticpp::mail;

namespace com::example::smtpclient::security {

/// Runnable example: implicit TLS (SMTPS) with authentication.
class ImplicitTlsAuthDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_SMTP_DEMO_HOST"_s);
      const String user = System::getEnv("SRISHTI_SMTP_DEMO_USER"_s);
      const String from = System::getEnv("SRISHTI_SMTP_DEMO_FROM"_s);
      const String to   = System::getEnv("SRISHTI_SMTP_DEMO_TO"_s);

      if (host.isNull() || user.isNull() || from.isNull() || to.isNull()) {
         System::out.println("Set SRISHTI_SMTP_DEMO_HOST, SRISHTI_SMTP_DEMO_USER,"_s);
         System::out.println("SRISHTI_SMTP_DEMO_PASS, SRISHTI_SMTP_DEMO_FROM, and"_s);
         System::out.println("SRISHTI_SMTP_DEMO_TO to point this demo at an SMTPS server. Exiting."_s);
         return;
      }

      SmtpClient::Builder builder =
         SmtpClient::newBuilder()
         .host(host)
         .security(SmtpSecurity::TLS)       // implicit TLS; port defaults to 465
         .credentials(user, System::getEnv("SRISHTI_SMTP_DEMO_PASS"_s))
         .authentication(SmtpAuthMechanism::AUTO);

      const String port = System::getEnv("SRISHTI_SMTP_DEMO_PORT"_s);

      if (!port.isNull()) {
         builder.port(Integer::parseInt(port));
      }

      // Private-CA deployments: trust the CA certificate explicitly.
      // Hostname verification stays on either way.
      const String caPem = System::getEnv("SRISHTI_SMTP_DEMO_CA_PEM"_s);

      if (!caPem.isNull()) {
         SSLParameters parameters;

         parameters.setTrustedCertificates(Array<Certificate>::of(
                                              Certificate::of("X.509"_s, readAllBytes(File(caPem)))));
         builder.sslParameters(parameters);
      }

      const EmailMessage message =
         EmailMessage::newBuilder()
         .from(EmailAddress(from, "TLS Demo"_s))
         .to(to)
         .subject("Sent over implicit TLS with AUTH"_s)
         .textBody("This message crossed an implicitly encrypted connection.\n"_s)
         .build();

      try {
         const SmtpSendResult result = builder.build().sendDetailed(message);

         System::out.println("sent: "_s + result.messageId());
      } catch (const SmtpTlsException& failure) {
         System::out.println("TLS failed (certificate/handshake): "_s + failure.getMessage());
      } catch (const SmtpAuthenticationException& failure) {
         // Carries the server's reply, never the credentials.
         System::out.println("authentication failed: "_s + failure.getMessage());
      } catch (const SmtpException& failure) {
         System::out.println("send failed: "_s + failure.getMessage());
      }
   }

private:
   static Array<subyte> readAllBytes(const File& file) {
      // Room for the whole file; what the buffer holds is what the reads put there.
      const sint           wanted = static_cast<sint>(file.length());
      DynamicArray<subyte> bytes(wanted);
      FileInputStream      input(file);

      while (bytes.size() < wanted) {
         const sint read = input.read(bytes, bytes.size(), wanted - bytes.size());

         if (read < 0_si) {
            break;
         }
      }
      input.close();
      return(bytes.releaseAsArray());
   }
};
} // namespace com::example::smtpclient::security

SRISHTI_MAIN(com::example::smtpclient::security::ImplicitTlsAuthDemo)
