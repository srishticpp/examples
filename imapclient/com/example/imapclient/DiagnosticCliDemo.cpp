// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti IMAP client: a small diagnostic CLI ("simap") for live servers.
//
// Subcommands (first program argument, default "info"):
//   info                     greeting + CAPABILITY, no authentication
//   list                     LIST "" * after LOGIN
//   status  <mailbox>        STATUS counters for one mailbox
//   search  <mailbox> <crit> UID SEARCH in one mailbox (e.g. UNSEEN)
//   fetch   <mailbox> <uid>  UID FETCH metadata for one message
//   sync    <mailbox>        UIDVALIDITY/UIDNEXT checkpoint snapshot
//
// Credentials NEVER travel on the command line — a password in argv is
// visible to every process on the machine. They come from the
// environment (or a token provider / protected config in real
// deployments):
//   export SRISHTI_IMAP_CLI_HOST=imap.example.com
//   export SRISHTI_IMAP_CLI_PORT=993          # optional (default 993)
//   export SRISHTI_IMAP_CLI_SECURITY=tls      # tls | plaintext
//   export SRISHTI_IMAP_CLI_USER=user@example.com
//   export SRISHTI_IMAP_CLI_PASS=secret
// The demo exits gracefully when HOST is unset.
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Reader.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Writer.hpp"
#include "com/srishticpp/net/Socket.hpp"
#include "com/srishticpp/net/ssl/SSLParameters.hpp"
#include "com/srishticpp/net/ssl/SSLSocket.hpp"
#include "com/srishticpp/net/ssl/SSLSocketFactory.hpp"

#include "com/srishticpp/lang/InputStreamReader.hpp"
#include "com/srishticpp/lang/OutputStreamWriter.hpp"
using com::srishticpp::net::Socket;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::net::ssl;

namespace com::example::imapclient {

/// Runnable example: a small diagnostic CLI ("simap") for live servers.
class DiagnosticCliDemo {
public:
   static void main(const Array<String>& args) {
      const String host = System::getEnv("SRISHTI_IMAP_CLI_HOST"_s);

      if (host.isNull()) {
         System::out.println("Set SRISHTI_IMAP_CLI_HOST (plus optionally _PORT,"_s);
         System::out.println("_SECURITY, _USER, _PASS) to point this tool at an"_s);
         System::out.println("IMAP server. Passwords never belong in argv. Exiting."_s);
         return;
      }

      const String portText = System::getEnv("SRISHTI_IMAP_CLI_PORT"_s);
      const sint   port     = portText.isNull()
                              ? 993_si : Integer::parseInt(portText);
      const String security = System::getEnv("SRISHTI_IMAP_CLI_SECURITY"_s);
      const sbool  plain    = !security.isNull() &&
                              security.equalsIgnoreCase("plaintext"_s);
      const String user    = System::getEnv("SRISHTI_IMAP_CLI_USER"_s);
      const String pass    = System::getEnv("SRISHTI_IMAP_CLI_PASS"_s);
      const String command = args.length() > 0_si ? args[0_si] : "info"_s;
      const String mailbox = args.length() > 1_si ? args[1_si] : "INBOX"_s;
      const String extra   = args.length() > 2_si ? args[2_si] : "UNSEEN"_s;

      System::out.formatln(
         "simap {} -> {}:{}{}"_s,
         command, host, Integer::toString(port), (plain ? " (plaintext)"_s : " (TLS)"_s));

      // Connect (implicit TLS by default; plaintext only when asked).
      Socket    tcp(host, port);
      SSLSocket tls;

      if (!plain) {
         const SSLSocketFactory factory("TLS"_s, SSLParameters());

         tls = factory.createSocket(tcp, host);
      }

      SafePointer<InputStream> input = plain ? tcp.getInputStream() : tls.getInputStream();
      InputStreamReader        reader(input);
      OutputStreamWriter       writer(plain ? tcp.getOutputStream()
                         : tls.getOutputStream());

      // Greeting first, always.
      const String greeting = reader.readLine();

      System::out.println("S: "_s +
                          (greeting.isNull() ? "(no greeting)"_s : greeting));

      sint tagNumber = 0_si;
      auto nextTag   = [&tagNumber]() {
                          ++tagNumber;
                          return("D"_s + Integer::toString(tagNumber));
                       };

      if (command.equals("info"_s)) {
         (void)exchange(reader, writer, nextTag(), "CAPABILITY"_s);
         (void)exchange(reader, writer, nextTag(), "LOGOUT"_s);
         return;
      }

      // Everything else needs credentials — from the environment,
      // never from argv.
      if (user.isNull() || pass.isNull()) {
         System::out.println("This subcommand needs SRISHTI_IMAP_CLI_USER and"_s);
         System::out.println("SRISHTI_IMAP_CLI_PASS in the environment. Exiting."_s);
         return;
      }
      if (!exchange(reader, writer, nextTag(),
                    String::format("LOGIN {} {}"_s, quoted(user), quoted(pass)), true)) {
         return;
      }

      if (command.equals("list"_s)) {
         (void)exchange(reader, writer, nextTag(), "LIST \"\" \"*\""_s);
      } else if (command.equals("status"_s)) {
         (void)exchange(reader, writer, nextTag(),
                        "STATUS "_s + quoted(mailbox) +
                        " (MESSAGES UNSEEN UIDNEXT UIDVALIDITY)"_s);
      } else if (command.equals("search"_s)) {
         if (exchange(reader, writer, nextTag(), "SELECT "_s + quoted(mailbox))) {
            (void)exchange(reader, writer, nextTag(), "UID SEARCH "_s + extra);
         }
      } else if (command.equals("fetch"_s)) {
         if (exchange(reader, writer, nextTag(), "SELECT "_s + quoted(mailbox))) {
            (void)exchange(reader, writer, nextTag(),
                           "UID FETCH "_s + extra +
                           " (UID FLAGS INTERNALDATE RFC822.SIZE ENVELOPE)"_s);
         }
      } else if (command.equals("sync"_s)) {
         // The neutral checkpoint inputs: identity generation + next UID.
         (void)exchange(reader, writer, nextTag(),
                        "STATUS "_s + quoted(mailbox) +
                        " (UIDVALIDITY UIDNEXT)"_s);
      } else {
         System::out.println("Unknown subcommand: "_s + command);
         System::out.println("Try: info | list | status | search | fetch | sync"_s);
      }
      (void)exchange(reader, writer, nextTag(), "LOGOUT"_s);
   }

private:
   // Quotes one IMAP string argument (escaping backslash and quote).
   static String quoted(const String& value) {
      StringBuilder out;

      out.append('"');
      for (sint i = 0_si; i < value.length(); ++i) {
         const schar ch = value.charAt(i);

         if (ch == '"' || ch == '\\') {
            out.append('\\');
         }
         out.append(ch);
      }
      out.append('"');
      return(out.toString());
   }

   // Sends one tagged command and prints responses up to its completion.
   // Returns true when the completion was OK.
   static sbool exchange(Reader& reader, Writer& writer, const String& tag,
                         const String& command, sbool redactCommand = false) {
      System::out.println("C: "_s +
                          (redactCommand ? tag + " LOGIN <redacted>"_s
                           : tag + " "_s + command));
      writer.write(String::format("{} {}\r\n"_s, tag, command));
      writer.flush();
      for ( ; ; ) {
         const String line = reader.readLine();

         if (line.isNull()) {
            System::out.println("S: (connection closed)"_s);
            return(false);
         }
         System::out.println("S: "_s + line);
         if (line.startsWith(tag + " "_s)) {
            return(line.startsWith(tag + " OK"_s));
         }
      }
   }
};
} // namespace com::example::imapclient

SRISHTI_MAIN(com::example::imapclient::DiagnosticCliDemo)
