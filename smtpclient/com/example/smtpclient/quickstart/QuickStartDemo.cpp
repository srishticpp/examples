// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SMTP client: send a transactional email through a real server.
//
// SmtpClient is a focused outbound-email client: build an immutable client
// (host, security mode, credentials), build an immutable EmailMessage, then
// send() it over a fresh connection running the full SMTP submission
// sequence (EHLO, STARTTLS, AUTH, MAIL FROM, RCPT TO, DATA). The default
// security mode is START_TLS: the connection starts in plaintext and is
// upgraded before any credentials or content are sent — if the server does
// not offer STARTTLS, the send fails instead of downgrading.
//
// This demo needs a live SMTP server. Configure it via environment
// variables and it exits gracefully when they are unset:
//   export SRISHTI_SMTP_DEMO_HOST=smtp.example.com
//   export SRISHTI_SMTP_DEMO_PORT=587            # optional (defaults by mode)
//   export SRISHTI_SMTP_DEMO_USER=sender@example.com   # optional (enables AUTH)
//   export SRISHTI_SMTP_DEMO_PASS=secret
//   export SRISHTI_SMTP_DEMO_FROM=sender@example.com
//   export SRISHTI_SMTP_DEMO_TO=recipient@example.com
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mail/EmailAddress.hpp"
#include "com/srishticpp/mail/EmailMessage.hpp"
#include "com/srishticpp/mail/smtp/SmtpClient.hpp"
#include "com/srishticpp/mail/smtp/SmtpException.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail;
using namespace com::srishticpp::mail::smtp;
using com::srishticpp::time::Duration;

namespace com::example::smtpclient::quickstart {

/// Runnable example: send a transactional email through a real server.
class QuickStartDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_SMTP_DEMO_HOST"_s);
      const String from = System::getEnv("SRISHTI_SMTP_DEMO_FROM"_s);
      const String to   = System::getEnv("SRISHTI_SMTP_DEMO_TO"_s);

      if (host.isNull() || from.isNull() || to.isNull()) {
         System::out.println("Set SRISHTI_SMTP_DEMO_HOST, SRISHTI_SMTP_DEMO_FROM, and"_s);
         System::out.println("SRISHTI_SMTP_DEMO_TO (plus optionally _PORT/_USER/_PASS)"_s);
         System::out.println("to point this demo at an SMTP server. Exiting."_s);
         return;
      }

      // Build the client: immutable and thread-safe, so one instance can be
      // shared and reused for every send in an application.
      SmtpClient::Builder builder =
         SmtpClient::newBuilder()
         .host(host)
         .security(SmtpSecurity::START_TLS)        // the default, shown explicitly
         .connectTimeout(Duration::ofSeconds(10_sl))
         .readTimeout(Duration::ofSeconds(30_sl));

      const String port = System::getEnv("SRISHTI_SMTP_DEMO_PORT"_s);
      if (!port.isNull()) {
         builder.port(Integer::parseInt(port));     // otherwise 587 for START_TLS
      }

      const String user = System::getEnv("SRISHTI_SMTP_DEMO_USER"_s);
      if (!user.isNull()) {
         // AUTH PLAIN or AUTH LOGIN, negotiated from the server's post-TLS
         // EHLO advertisement. Credentials over PLAINTEXT are rejected at
         // build(), and they never appear in exceptions or toString().
         builder.credentials(user, System::getEnv("SRISHTI_SMTP_DEMO_PASS"_s));
      }

      const SmtpClient client = builder.build();

      // Build the message. Validation happens up front: addresses are strict
      // ASCII mailboxes, and no header value can ever carry CR/LF, so command
      // and header injection are impossible by construction. Unicode is fine
      // in display names, subjects, and bodies (encoded automatically).
      const EmailMessage message =
         EmailMessage::newBuilder()
         .from(EmailAddress(from, "Srishti Quick Start"_s))
         .to(to)
         .subject("Srishti smtpclient quick start ✓"_s)
         .textBody("Hello!\n\nThis message was sent by the Srishti SMTP client.\n"_s)
         .build();

      try {
         const SmtpSendResult result = client.sendDetailed(message);

         System::out.println("accepted by the server queue"_s);
         System::out.println("  message id: "_s + result.messageId());
         System::out.formatln("  reply: {} {}"_s, result.responseCode(), result.responseText());
      } catch (const SmtpException& failure) {
         // deliveryState() distinguishes a message that was definitely not
         // sent from one whose fate is unknown (connection lost while the
         // final reply was in flight) — never blind-retry UNKNOWN failures.
         const String state = failure.deliveryState() == SmtpDeliveryState::NOT_SENT
                             ? "NOT_SENT"_s : "UNKNOWN"_s;
         System::out.formatln("send failed ({}): {}"_s, state, failure.getMessage());
      }
   }
};
} // namespace com::example::smtpclient::quickstart

SRISHTI_MAIN(com::example::smtpclient::quickstart::QuickStartDemo)
