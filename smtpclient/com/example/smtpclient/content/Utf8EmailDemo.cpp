// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SMTP client: fully internationalized (UTF-8) email.
//
// Unicode flows through every human-readable field without any manual
// encoding — the client picks the standards-compliant wire form:
//   display names  -> RFC 2047 encoded words (=?UTF-8?B?...?=), chunked at
//                     character boundaries so no code point is ever split
//   subject        -> RFC 2047 encoded words, folded across header lines
//   text/HTML body -> UTF-8, quoted-printable transfer encoding
//   attachment name-> RFC 2231 extended parameter (filename*=UTF-8''...)
//                     plus an ASCII fallback for legacy mail readers
//
// One deliberate V1 limit: the mailbox addresses themselves (local@domain)
// are ASCII-only — SMTPUTF8/EAI addresses are not supported. Use punycode
// (xn--...) for internationalized domains; it passes as ordinary ASCII.
//
// This demo needs a live SMTP server. Configure it via environment
// variables (see ../quickstart/QuickStartDemo.cpp) and it exits gracefully when unset:
//   SRISHTI_SMTP_DEMO_HOST / _PORT / _USER / _PASS / _FROM / _TO
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mail/EmailAddress.hpp"
#include "com/srishticpp/mail/EmailAttachment.hpp"
#include "com/srishticpp/mail/EmailMessage.hpp"
#include "com/srishticpp/mail/smtp/SmtpClient.hpp"
#include "com/srishticpp/mail/smtp/SmtpException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail;
using namespace com::srishticpp::mail::smtp;

namespace com::example::smtpclient::content {

/// Runnable example: fully internationalized (UTF-8) email.
class Utf8EmailDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_SMTP_DEMO_HOST"_s);
      const String from = System::getEnv("SRISHTI_SMTP_DEMO_FROM"_s);
      const String to   = System::getEnv("SRISHTI_SMTP_DEMO_TO"_s);

      if (host.isNull() || from.isNull() || to.isNull()) {
         System::out.println("Set SRISHTI_SMTP_DEMO_HOST, SRISHTI_SMTP_DEMO_FROM, and"_s);
         System::out.println("SRISHTI_SMTP_DEMO_TO to point this demo at an SMTP server. Exiting."_s);
         return;
      }

      SmtpClient::Builder builder = SmtpClient::newBuilder().host(host);
      const String        port    = System::getEnv("SRISHTI_SMTP_DEMO_PORT"_s);

      if (!port.isNull()) {
         builder.port(Integer::parseInt(port));
      }

      const String user = System::getEnv("SRISHTI_SMTP_DEMO_USER"_s);

      if (!user.isNull()) {
         builder.credentials(user, System::getEnv("SRISHTI_SMTP_DEMO_PASS"_s));
      }

      // Multi-script body: Latin with diacritics, Greek, Cyrillic, Japanese,
      // and emoji — all carried as UTF-8 quoted-printable.
      const String text =
         "Grüße aus München!\n"_s +
         "\n"_s +
         "Καλημέρα — Доброе утро — おはようございます 🌅\n"_s +
         "\n"_s +
         "Prices such as 4,99 € and names such as Nguyễn, Şükrü, and 佐藤\n"_s +
         "arrive exactly as written, on every standards-compliant reader.\n"_s;

      const String html =
         "<p>Grüße aus <b>München</b>!</p>"_s +
         "<p>Καλημέρα — Доброе утро — おはようございます 🌅</p>"_s +
         "<p>Prices such as 4,99&nbsp;€ and names such as Nguyễn, Şükrü,"_s +
         " and 佐藤 arrive exactly as written.</p>"_s;

      const EmailMessage message =
         EmailMessage::newBuilder()
         // Unicode display name; the mailbox address stays ASCII.
         .from(EmailAddress(from, "Müller & Söhne GmbH ☀"_s))
         .to(to)
         .replyTo(EmailAddress(from, "Kundenbetreuung"_s))
         .subject("Bestellbestätigung № 48213 — ご注文の確認 ✓"_s)
         .textBody(text)
         .htmlBody(html)
         // Unicode attachment file name: transmitted as RFC 2231
         // filename*=UTF-8''... with an ASCII filename= fallback.
         .attachment(EmailAttachment::fromBytes(
                        "rechnung-№48213-領収書.txt"_s,
                        text.getBytes(Charset::UTF_8),
                        "text/plain"_s))
         .build();

      try {
         const SmtpSendResult result = builder.build().sendDetailed(message);

         System::out.println("sent UTF-8 message: "_s + result.messageId());
      } catch (const SmtpException& failure) {
         System::out.println("send failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::smtpclient::content

SRISHTI_MAIN(com::example::smtpclient::content::Utf8EmailDemo)
