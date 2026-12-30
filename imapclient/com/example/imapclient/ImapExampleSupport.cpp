/*
 * Shared helpers for the IMAP client examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/imapclient/ImapExampleSupport.hpp"

#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::imapclient {

void ImapExampleSupport::printMissingHostHint() {
   System::out.println("Set SRISHTI_IMAP_DEMO_HOST (plus optionally _PORT,"_s);
   System::out.println("_SECURITY=tls|plaintext, _USER, _PASS, _TOKEN) to point"_s);
   System::out.println("this example at an IMAP server. Passwords and tokens"_s);
   System::out.println("never belong in argv. Exiting."_s);
}

String ImapExampleSupport::quoted(const String& value) {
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

sbool ImapExampleSupport::exchange(Reader& reader, Writer& writer, const String& tag,
                                   const String& command, const String& redacted) {
   System::out.println(String::format("C: {} {}"_s, tag, redacted.isEmpty() ? command : redacted));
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
} // namespace com::example::imapclient
