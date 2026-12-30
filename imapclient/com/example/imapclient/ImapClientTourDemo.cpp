// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti IMAP client: a self-contained tour of the common operations.
//
// This demo needs no configuration and no network beyond the loopback
// interface. It starts a tiny scripted IMAP server on 127.0.0.1, then
// drives a client through the operations an application performs against a
// real mailbox, printing the exact command/response dialogue for each:
//
//   * list mailboxes            LIST "" "*"
//   * search unread messages    SELECT + UID SEARCH UNSEEN
//   * read a message            UID FETCH n (BODY.PEEK[])   — no \Seen set
//   * mark a message read       UID STORE n +FLAGS (\Seen)
//   * download an attachment    UID FETCH n (BODYSTRUCTURE) then BODY.PEEK[2]
//   * move a message            UID MOVE n Archive
//   * incremental sync anchor   STATUS (UIDVALIDITY UIDNEXT)
//   * IDLE monitoring           IDLE / +idling / unsolicited EXISTS / DONE
//
// The reads use BODY.PEEK, so fetching content never sets the \Seen flag —
// "read" (fetched) and "seen" (flagged) stay independent. Marking read is
// a separate, explicit STORE.
//
// The mini server is deliberately minimal: it returns canned but
// self-consistent responses so the whole run is deterministic. A real
// server is driven by the internal IMAP client components; here the raw
// dialogue is shown for clarity.
#include "com/example/imapclient/ImapExampleSupport.hpp"
#include "com/example/imapclient/TagGenerator.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/net/InetAddress.hpp"
#include "com/srishticpp/net/InetSocketAddress.hpp"
#include "com/srishticpp/net/ServerSocket.hpp"
#include "com/srishticpp/net/Socket.hpp"

#include "com/srishticpp/lang/InputStreamReader.hpp"
#include "com/srishticpp/lang/OutputStreamWriter.hpp"
using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;

namespace com::example::imapclient {

/// Runnable example: a self-contained tour of the common operations.
class ImapClientTourDemo {
public:
   static void main(sunused const Array<String>& args) {
      ServerSocket server;

      server.setReuseAddress(true);
      server.bind(InetSocketAddress(InetAddress::getByName("127.0.0.1"_s),
                                    0_si), 1_si);

      SafePointer<Thread> serverThread = Thread::of([&server]() {
            try {
               runMiniImapServer(server);
            } catch (...) {
            }
         });

      serverThread->start();

      Socket tcp("127.0.0.1"_s, server.getLocalPort());
      SafePointer<InputStream> input = tcp.getInputStream();
      InputStreamReader        reader(input);
      OutputStreamWriter       writer(tcp.getOutputStream());

      const String greeting = reader.readLine();

      System::out.println("S: "_s + greeting);

      TagGenerator tags;

      System::out.println("\n# authenticate"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(),
                                         String::format("LOGIN {} {}"_s,
                                                        ImapExampleSupport::quoted("demo"_s),
                                                        ImapExampleSupport::quoted("secret"_s)),
                                         "LOGIN <redacted>"_s);

      System::out.println("\n# list mailboxes"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "LIST \"\" \"*\""_s);

      System::out.println("\n# open INBOX"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(),
                                         "SELECT "_s + ImapExampleSupport::quoted("INBOX"_s));

      System::out.println("\n# search unread messages"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "UID SEARCH UNSEEN"_s);

      System::out.println("\n# read message UID 2 (BODY.PEEK: does not set \\Seen)"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "UID FETCH 2 (BODY.PEEK[])"_s);

      System::out.println("\n# mark message UID 2 as read"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(),
                                         "UID STORE 2 +FLAGS (\\Seen)"_s);

      System::out.println("\n# inspect structure of UID 4, then download its attachment"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "UID FETCH 4 (BODYSTRUCTURE)"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "UID FETCH 4 (BODY.PEEK[2])"_s);

      System::out.println("\n# move message UID 4 to Archive"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(),
                                         "UID MOVE 4 "_s + ImapExampleSupport::quoted("Archive"_s));

      System::out.println("\n# incremental-sync anchor (UIDVALIDITY + UIDNEXT)"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(),
                                         "STATUS "_s + ImapExampleSupport::quoted("INBOX"_s) +
                                         " (UIDVALIDITY UIDNEXT)"_s);

      System::out.println("\n# monitor for changes with IDLE"_s);
      monitorWithIdle(reader, writer, tags.next());

      System::out.println("\n# done"_s);
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "LOGOUT"_s);

      tcp.close();
      serverThread->join();
      server.close();
   }

private:
   static void writeLine(Writer& writer, const String& line) {
      writer.write(line);
      writer.flush();
   }

   // A single-connection scripted IMAP server. It greets, then answers each
   // tagged command with a canned, self-consistent response, matching the
   // tag the client used so the client's completion detection works.
   static void runMiniImapServer(ServerSocket& server) {
      Socket accepted = server.accept();
      SafePointer<InputStream> input = accepted.getInputStream();
      InputStreamReader        reader(input);
      OutputStreamWriter       writer(accepted.getOutputStream());

      writeLine(writer, "* OK [CAPABILITY IMAP4rev2 MOVE IDLE UIDPLUS] ready\r\n"_s);

      for ( ; ; ) {
         const String line = reader.readLine();

         if (line.isNull()) {
            break;
         }

         const sint space = line.indexOfByte(static_cast<subyte>(' '));

         if (space < 0_si) {
            continue;
         }

         const String tag  = line.substring(0_si, space);
         const String rest = line.substring(space + 1_si);
         const String ok   = tag + " OK "_s;

         if (rest.startsWith("LOGIN"_s)) {
            writeLine(writer, ok + "[CAPABILITY IMAP4rev2 MOVE IDLE UIDPLUS] "_s
                      "authenticated\r\n"_s);
         } else if (rest.startsWith("LIST"_s)) {
            writeLine(writer, "* LIST (\\HasNoChildren) \"/\" \"INBOX\"\r\n"_s);
            writeLine(writer, "* LIST (\\HasNoChildren \\Archive) \"/\" \"Archive\"\r\n"_s);
            writeLine(writer, "* LIST (\\HasNoChildren \\Sent) \"/\" \"Sent\"\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.startsWith("SELECT"_s)) {
            writeLine(writer, "* 4 EXISTS\r\n"_s);
            writeLine(writer, "* OK [UIDVALIDITY 100] generation\r\n"_s);
            writeLine(writer, "* OK [UIDNEXT 6] next uid\r\n"_s);
            writeLine(writer, "* FLAGS (\\Seen \\Flagged \\Deleted)\r\n"_s);
            writeLine(writer, tag + " OK [READ-WRITE] selected\r\n"_s);
         } else if (rest.startsWith("UID SEARCH"_s)) {
            // UIDs 2 and 4 are unseen.
            writeLine(writer, "* SEARCH 2 4\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.startsWith("UID STORE"_s)) {
            // The flag update echoes the new flag set back.
            writeLine(writer, "* 2 FETCH (UID 2 FLAGS (\\Seen))\r\n"_s);
            writeLine(writer, ok + "stored\r\n"_s);
         } else if (rest.startsWith("UID MOVE"_s)) {
            // UIDPLUS reports the new UID, then the source is expunged.
            writeLine(writer, "* OK [COPYUID 101 4 7] moved\r\n"_s);
            writeLine(writer, "* 3 EXPUNGE\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.startsWith("STATUS"_s)) {
            writeLine(writer,
                      "* STATUS \"INBOX\" (UIDVALIDITY 100 UIDNEXT 6)\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.contains("BODYSTRUCTURE"_s)) {
            writeLine(writer,
                      "* 4 FETCH (UID 4 BODYSTRUCTURE ((\"text\" \"plain\" "
                      "(\"charset\" \"utf-8\") NIL NIL \"7bit\" 24 1) (\"application\" "
                      "\"pdf\" (\"name\" \"report.pdf\") NIL NIL \"base64\" 1024) "
                      "\"mixed\"))\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.contains("BODY.PEEK[2]"_s)) {
            // The attachment part, delivered as a literal.
            const String body = "JVBERi0xLjQK"_s;   // "%PDF-1.4\n" in base64

            writeLine(writer, String::format("* 4 FETCH (UID 4 BODY[2] {{{}}}\r\n"_s, body.length()));
            writeLine(writer, body + "\r\n"_s);
            writeLine(writer, ")\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.contains("BODY.PEEK[]"_s)) {
            // The whole message, delivered as a literal. PEEK does not mark it
            // \Seen, so no FETCH FLAGS update follows.
            const String message =
               "From: Alice <alice@example.com>\r\n"
               "Subject: Quarterly report\r\n"
               "\r\n"
               "See the attached report.\r\n"_s;

            writeLine(writer, String::format("* 2 FETCH (UID 2 BODY[] {{{}}}\r\n"_s, message.length()));
            writeLine(writer, message);
            writeLine(writer, ")\r\n"_s);
            writeLine(writer, ok + "done\r\n"_s);
         } else if (rest.startsWith("IDLE"_s)) {
            writeLine(writer, "+ idling\r\n"_s);
            // An unsolicited change arrives while idling: a new message.
            writeLine(writer, "* 5 EXISTS\r\n"_s);

            const String done = reader.readLine();   // expects "DONE"

            (void)done;
            writeLine(writer, ok + "idle done\r\n"_s);
         } else if (rest.startsWith("LOGOUT"_s)) {
            writeLine(writer, "* BYE logging out\r\n"_s);
            writeLine(writer, ok + "logout\r\n"_s);
            break;
         } else {
            writeLine(writer, tag + " BAD unknown command\r\n"_s);
         }
      }
      accepted.close();
   }

   // Runs the client half of the IDLE exchange manually: IDLE, read the
   // continuation and the unsolicited change, then DONE and the completion.
   static void monitorWithIdle(Reader& reader, Writer& writer, const String& tag) {
      System::out.println("C: "_s + tag + " IDLE"_s);
      writeLine(writer, tag + " IDLE\r\n"_s);

      const String continuation = reader.readLine();   // "+ idling"

      System::out.println("S: "_s + continuation);

      const String change = reader.readLine();          // unsolicited "* 5 EXISTS"

      System::out.println("S: "_s + change + "   <- change noticed while idling"_s);

      System::out.println("C: DONE"_s);
      writeLine(writer, "DONE\r\n"_s);
      for ( ; ; ) {
         const String line = reader.readLine();

         if (line.isNull() || line.startsWith(tag + " "_s)) {
            if (!line.isNull()) {
               System::out.println("S: "_s + line);
            }
            break;
         }
         System::out.println("S: "_s + line);
      }
   }
};
} // namespace com::example::imapclient

SRISHTI_MAIN(com::example::imapclient::ImapClientTourDemo)
