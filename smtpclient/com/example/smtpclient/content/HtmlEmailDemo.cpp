// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SMTP client: HTML email with a plain-text alternative.
//
// Setting both textBody() and htmlBody() produces a multipart/alternative
// message: mail readers that render HTML show the rich part, everything
// else (and spam filters, which distrust HTML-only mail) falls back to the
// text part. Always provide both for transactional email. Bodies are UTF-8
// and quoted-printable encoded automatically; Unicode subjects and display
// names become RFC 2047 encoded words on the wire.
//
// This demo needs a live SMTP server. Configure it via environment
// variables (see ../quickstart/QuickStartDemo.cpp) and it exits gracefully when unset:
//   SRISHTI_SMTP_DEMO_HOST / _PORT / _USER / _PASS / _FROM / _TO
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mail/EmailAddress.hpp"
#include "com/srishticpp/mail/EmailMessage.hpp"
#include "com/srishticpp/mail/smtp/SmtpClient.hpp"
#include "com/srishticpp/mail/smtp/SmtpException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail;
using namespace com::srishticpp::mail::smtp;

namespace com::example::smtpclient::content {

/// Runnable example: HTML email with a plain-text alternative.
class HtmlEmailDemo {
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

      // The HTML part: inline CSS only — mail readers ignore <style> blocks
      // and external stylesheets. Keep the markup table-free and simple.
      const String html =
         "<div style=\"font-family:sans-serif;max-width:480px\">"_s +
         "<h2 style=\"color:#1a7f37\">Reservation confirmed ✓</h2>"_s +
         "<p>Hi,</p>"_s +
         "<p>Your reservation <b>#48213</b> is confirmed for "_s +
         "<b>Monday, 20 July</b> at the airport location.</p>"_s +
         "<p style=\"margin:24px 0\">"_s +
         "<a href=\"https://example.com/reservations/48213\" "_s +
         "style=\"background:#1a7f37;color:#fff;padding:10px 18px;"_s +
         "text-decoration:none;border-radius:4px\">View reservation</a></p>"_s +
         "<p style=\"color:#666;font-size:12px\">Fox Rent A Car · "_s +
         "reply to this message to reach support.</p>"_s +
         "</div>"_s;

      // The plain-text alternative carries the same information — never
      // leave it as an afterthought like "please view in HTML".
      const String text =
         "Reservation confirmed\n"_s +
         "\n"_s +
         "Your reservation #48213 is confirmed for Monday, 20 July\n"_s +
         "at the airport location.\n"_s +
         "\n"_s +
         "View it here: https://example.com/reservations/48213\n"_s;

      const EmailMessage message =
         EmailMessage::newBuilder()
         .from(EmailAddress(from, "Fox Rent A Car"_s))
         .to(to)
         .subject("Reservation #48213 confirmed ✓"_s)
         .textBody(text)
         .htmlBody(html)
         .build();

      try {
         const SmtpSendResult result = builder.build().sendDetailed(message);

         System::out.println("sent as multipart/alternative: "_s + result.messageId());
      } catch (const SmtpException& failure) {
         System::out.println("send failed: "_s + failure.getMessage());
      }
   }
};
} // namespace com::example::smtpclient::content

SRISHTI_MAIN(com::example::smtpclient::content::HtmlEmailDemo)
