// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti SMTP client: fully self-contained send against an in-process
// mini SMTP server.
//
// This demo needs no configuration and no network beyond the loopback
// interface: it starts a tiny scripted SMTP server on 127.0.0.1, points an
// SmtpClient at it in PLAINTEXT mode (fine for a loopback demo; real
// deployments should keep the default START_TLS), sends a message, and
// prints both the client's result and the raw SMTP commands the server
// saw — a compact way to watch the whole submission dialogue:
//
//   EHLO, MAIL FROM, RCPT TO (one per recipient, Bcc included), DATA,
//   the dot-terminated MIME payload, QUIT.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Reader.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Writer.hpp"
#include "com/srishticpp/net/InetAddress.hpp"
#include "com/srishticpp/net/InetSocketAddress.hpp"
#include "com/srishticpp/net/ServerSocket.hpp"
#include "com/srishticpp/net/Socket.hpp"
#include "com/srishticpp/mail/EmailAddress.hpp"
#include "com/srishticpp/mail/EmailMessage.hpp"
#include "com/srishticpp/mail/smtp/SmtpClient.hpp"
#include "com/srishticpp/mail/smtp/SmtpException.hpp"

#include "com/srishticpp/lang/InputStreamReader.hpp"
#include "com/srishticpp/lang/OutputStreamWriter.hpp"
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail::smtp;
using namespace com::srishticpp::mail;
using namespace com::srishticpp::net;

namespace com::example::smtpclient::quickstart {

/// Runnable example: fully self-contained send against an in-process.
class LoopbackDemo {
public:
   static void main(sunused const Array<String>& args) {
      ServerSocket server;

      server.setReuseAddress(true);
      server.bind(InetSocketAddress(InetAddress::getByName("127.0.0.1"_s), 0_si), 1_si);

      StringBuilder       transcript;
      StringBuilder       payload;
      SafePointer<Thread> serverThread = Thread::of([&server, &transcript, &payload]() {
            try {
               runMiniSmtpServer(server, transcript, payload);
            } catch (...) {
            }
         });

      serverThread->start();

      const SmtpClient client =
         SmtpClient::newBuilder()
         .host("127.0.0.1"_s)
         .port(server.getLocalPort())
         .security(SmtpSecurity::PLAINTEXT)     // loopback demo only
         .build();

      // Bcc goes into the SMTP envelope (its own RCPT TO below) but never
      // into the message headers — check the payload printed at the end.
      const EmailMessage message =
         EmailMessage::newBuilder()
         .from(EmailAddress("noreply@example.com"_s, "Loopback Demo"_s))
         .to("customer@example.com"_s)
         .bcc("archive@example.com"_s)
         .subject("Hello from the loopback demo"_s)
         .textBody("First line.\nSecond line.\n"_s)
         .build();

      try {
         const SmtpSendResult result = client.sendDetailed(message);

         System::out.formatln("client result: {} {}"_s, result.responseCode(), result.responseText());
         System::out.println("message id:    "_s + result.messageId());
      } catch (const SmtpException& failure) {
         System::out.println("send failed: "_s + failure.getMessage());
      }
      serverThread->join();
      server.close();

      System::out.println(""_s);
      System::out.println("SMTP dialogue seen by the mini server:"_s);
      System::out.print(transcript.toString());
      System::out.println(""_s);
      System::out.println("MIME payload (as transmitted, dot-stuffed):"_s);
      System::out.print(payload.toString());
   }

private:
   // Reads one SMTP command, remembers it, and answers with a canned reply.
   static void answer(Reader& reader, Writer& writer, StringBuilder& transcript, const String& reply) {
      const String command = reader.readLine();

      if (command.isNull()) {
         return;
      }
      transcript.append("  C: "_s + command + "\n"_s);
      transcript.append("  S: "_s + reply);
      writer.write(reply);
      writer.flush();
   }

   // A minimal single-connection SMTP server: greets, accepts one message,
   // and records everything it sees.
   static void runMiniSmtpServer(ServerSocket& server, StringBuilder& transcript, StringBuilder& payload) {
      Socket accepted = server.accept();
      SafePointer<InputStream> input = accepted.getInputStream();
      InputStreamReader        reader(input);
      OutputStreamWriter       writer(accepted.getOutputStream());

      transcript.append("  S: 220 mini.example.com ESMTP\r\n"_s);
      writer.write("220 mini.example.com ESMTP\r\n"_s);
      writer.flush();

      answer(reader, writer, transcript, "250-mini.example.com\r\n250 SIZE 10485760\r\n"_s); // EHLO
      answer(reader, writer, transcript, "250 sender ok\r\n"_s);                             // MAIL FROM
      answer(reader, writer, transcript, "250 recipient ok\r\n"_s);                          // RCPT TO
      answer(reader, writer, transcript, "250 recipient ok\r\n"_s);                          // RCPT TO (bcc)
      answer(reader, writer, transcript, "354 end data with <CRLF>.<CRLF>\r\n"_s);           // DATA

      // Consume the message content through the dot terminator.
      for ( ; ; ) {
         const sint value = input->read();

         if (value < 0_si) {
            break;
         }
         payload.append(static_cast<schar>(value));
         if (payload.toString().endsWith("\r\n.\r\n"_s)) {
            break;
         }
      }
      transcript.append(String::format(
                           "  C: <{} bytes of MIME content, dot-terminated>\n"_s,
                           payload.toString().length()));
      transcript.append("  S: 250 2.0.0 queued as demo-0001\r\n"_s);
      writer.write("250 2.0.0 queued as demo-0001\r\n"_s);
      writer.flush();

      answer(reader, writer, transcript, "221 bye\r\n"_s);                                   // QUIT
      accepted.close();
   }
};
} // namespace com::example::smtpclient::quickstart

SRISHTI_MAIN(com::example::smtpclient::quickstart::LoopbackDemo)
