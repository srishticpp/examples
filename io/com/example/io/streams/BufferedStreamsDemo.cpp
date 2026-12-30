// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / io: buffered character streams.
//
// BufferedWriter batches writes to a wrapped Writer and adds newLine(), while
// BufferedReader adds readLine() over a wrapped Reader -- mirroring
// java.io.BufferedWriter / java.io.BufferedReader. Here the source and sink are
// in-memory StringWriter / StringReader, so the demo is fully self-contained.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/BufferedReader.hpp"
#include "com/srishticpp/io/BufferedWriter.hpp"
#include "com/srishticpp/io/StringReader.hpp"
#include "com/srishticpp/io/StringWriter.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::io;
// lang namespace: String, System and the primitive types (sint, ...).
using namespace com::srishticpp::lang;

namespace com::example::io::streams {

class BufferedStreamsDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Build a few lines of text through a BufferedWriter over a StringWriter.
      SafePointer<StringWriter> sink = SafePointer<StringWriter>::create();
      {
         BufferedWriter writer(sink);
         writer.write("red"_s);
         writer.newLine();
         writer.write("green"_s);
         writer.newLine();
         writer.write("blue"_s);
         writer.flush();
      }

      System::out.println("buffered text =\n"_s + sink->toString());

      // Read it back one line at a time. readLine() returns a null String at EOF.
      SafePointer<StringReader> source = SafePointer<StringReader>::create(sink->toString());
      BufferedReader            reader(source);
      sint lineNo = 1_si;
      for (String line = reader.readLine(); !line.isNull();
           line = reader.readLine()) {
         System::out.formatln("line {} = {}"_s, lineNo, line);
         ++lineNo;
      }
   }
};
} // namespace com::example::io::streams

SRISHTI_MAIN(com::example::io::streams::BufferedStreamsDemo)
