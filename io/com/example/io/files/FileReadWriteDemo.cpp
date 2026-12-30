// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / io: round-tripping text through a filesystem file.
//
// FileWriter writes UTF-8 text to a file and FileReader reads it back, the same
// way you would with java.io.FileWriter / java.io.FileReader. The demo writes a
// fixed path in the working directory, reads it back byte by byte, and prints the
// reconstructed contents so the run is deterministic.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/FileReader.hpp"
#include "com/srishticpp/io/FileWriter.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::io;
// lang namespace: String, System and the primitive types (sint, ...).
using namespace com::srishticpp::lang;

namespace com::example::io::files {

class FileReadWriteDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Written in the current working directory so the artifact stays local.
      const String path     = "srishti_io_filedemo.txt"_s;
      const String contents = "line one\nline two\n"_s;

      // Write: FileWriter truncates and owns the underlying file stream.
      {
         FileWriter writer(path);
         writer.write(contents);
         writer.close();
      }

      System::out.println("wrote   = "_s + path);

      // Read back: FileReader::read() returns the next character, or -1 at EOF.
      String roundTrip;
      {
         FileReader reader(path);
         sint       ch = reader.read();
         while (ch != -1) {
            roundTrip = roundTrip + String::valueOf(static_cast<schar>(ch));
            ch        = reader.read();
         }
         reader.close();
      }

      System::out.println("chars   = "_s + roundTrip.length());
      System::out.println("matches = "_s + roundTrip.equals(contents));
   }
};
} // namespace com::example::io::files

SRISHTI_MAIN(com::example::io::files::FileReadWriteDemo)
