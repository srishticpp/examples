// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / io: in-memory streams and writers.
//
// The `io` package mirrors java.io. This sample stays entirely in memory (no
// files) so it runs anywhere: a character-oriented StringWriter and a
// byte-oriented ByteArrayOutputStream, both read back as a String. Java
// analogy: java.io.StringWriter and java.io.ByteArrayOutputStream.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/ByteArrayOutputStream.hpp"
#include "com/srishticpp/io/StringWriter.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::io;
// lang namespace: String, System and the primitive types (sint, slong, ...).
using namespace com::srishticpp::lang;

namespace com::example::io::streams {

class StringStreamsDemo {
public:
   static void main(sunused const Array<String>& args) {
      // StringWriter implements the Writer interface over a growable buffer.
      StringWriter writer;

      writer.append("event=login"_s);
      writer.append(" user=srishti"_s);
      System::out.println("string writer = "_s + writer.toString());

      // ByteArrayOutputStream collects raw bytes, then decodes them as a String.
      ByteArrayOutputStream bytes;
      bytes.write("payload"_s.getBytes());
      System::out.println("bytes written = "_s + bytes.size());
      System::out.println("decoded       = "_s + bytes.toString());
   }
};
} // namespace com::example::io::streams

SRISHTI_MAIN(com::example::io::streams::StringStreamsDemo)
