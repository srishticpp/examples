// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SMTP client: rich message with alternative bodies and attachments.
//
// EmailMessage composes everything a transactional email needs: a plain-text
// body plus an HTML body (sent as multipart/alternative so every mail reader
// picks the best part it supports), file-backed attachments that are
// streamed — not loaded into memory — while the message is transmitted, and
// byte-backed attachments for generated content. Bcc recipients receive the
// message through the SMTP envelope but never appear in its headers.
//
// This demo needs a live SMTP server. Configure it via environment
// variables (see ../quickstart/QuickStartDemo.cpp) and it exits gracefully when unset:
//   SRISHTI_SMTP_DEMO_HOST / _PORT / _USER / _PASS / _FROM / _TO
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/FileOutputStream.hpp"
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

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail::smtp;
using namespace com::srishticpp::mail;

namespace com::example::smtpclient::content {

/// Runnable example: rich message with alternative bodies and attachments.
class AttachmentDemo {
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

      // A file-backed attachment records its size up front and streams the
      // file during DATA, so large reports never sit in memory. The content
      // type is inferred from the extension (here: text/csv).
      File report = File::createTempFile("srishti-demo-report"_s, ".csv"_s);
      {
         FileOutputStream out(report);
         out.write("day,reservations\nMonday,12\nTuesday,19\n"_s.getBytes(Charset::UTF_8));
         out.close();
      }

      // A byte-backed attachment carries generated content. Unicode file
      // names are transmitted with the standards-compliant RFC 2231 encoding
      // plus an ASCII fallback for legacy readers.
      const EmailAttachment inlineNotes = EmailAttachment::fromBytes(
         "notizen-übersicht.txt"_s,
         "Änderungen: keine.\n"_s.getBytes(Charset::UTF_8),
         "text/plain"_s);

      const EmailMessage message =
         EmailMessage::newBuilder()
         .from(EmailAddress(from, "Fox Rent A Car"_s))
         .to(to)
         .replyTo(EmailAddress(from, "Support"_s))
         .subject("Reservation confirmed — Ihre Reservierung ✓"_s)
         .textBody("Your reservation is confirmed.\nSee the attached report.\n"_s)
         .htmlBody("<p>Your reservation is <b>confirmed</b>.</p><p>See the attached report.</p>"_s)
         .attachment(EmailAttachment::fromFile(report))
         .attachment(inlineNotes)
         .build();

      try {
         const SmtpSendResult result = builder.build().sendDetailed(message);

         System::out.println("sent: "_s + result.messageId());
      } catch (const SmtpException& failure) {
         System::out.println("send failed: "_s + failure.getMessage());
      }
      report.deleteFile();
   }
};
} // namespace com::example::smtpclient::content

SRISHTI_MAIN(com::example::smtpclient::content::AttachmentDemo)
