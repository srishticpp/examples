// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / io.archive.zip: create, inspect and extract a ZIP archive.
//
// ZipOutputStream writes an archive entry by entry the same way
// java.util.zip.ZipOutputStream does: putNextEntry(...) starts an entry and
// write(...) appends its payload. ZipCreateOptions selects the default
// compression method and deflate level for the archive, while a ZipEntry can
// still override the method per entry. ZipFile then lists the entries and
// reads one payload back, and Zip::unzip extracts the whole archive with Zip
// Slip protection enabled by default. Everything is written in
// a new temporary directory, which the demo removes at the end.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/io/archive/zip/Zip.hpp"
#include "com/srishticpp/io/archive/zip/ZipFile.hpp"
#include "com/srishticpp/io/archive/zip/ZipOutputStream.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::io::compression::CompressionLevel;
using namespace com::srishticpp::io::archive::zip;
using namespace com::srishticpp::io;
// lang namespace: String, System, Array and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::io::archive {

class ZipArchiveDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A new directory with a name of its own, so nothing that exists is overwritten.
      const File   work       = Files::createTempDirectory("srishti-zip-demo-"_s);
      const String zipPath    = File(work, "demo.zip"_s).getPath();
      const String readmeText = "Hello from the Srishti ZIP demo"_s;

      // Creation options: compress deflated entries at the strongest level.
      // ZipCreateOptions can also change the default method for entries started
      // by name (setMethod) and, for the Zip facade, whether source timestamps
      // are recorded (setPreserveTimestamps).
      const ZipCreateOptions options =
         ZipCreateOptions::defaults().setCompressionLevel(CompressionLevel::BestCompression);

      System::out.println("options  = "_s + options.toString());

      // Create the archive entry by entry: a deflated text file, a stored (raw)
      // binary file overriding the default method per entry, and an explicit
      // directory entry (trailing '/').
      {
         ZipOutputStream zip(zipPath, options);

         zip.putNextEntry("docs/readme.txt"_s);
         zip.write(readmeText.getBytes());
         zip.closeEntry();

         zip.putNextEntry(ZipEntry("raw.bin"_s).setMethod(ZipCompressionMethod::Stored));
         zip.write(Array<subyte>::of(1_sub, 2_sub, 3_sub, 4_sub));
         zip.closeEntry();

         zip.putNextEntry("empty/"_s);
         zip.close(); // finalizes the open entry and writes the central directory
      }
      System::out.println("created  = "_s + zipPath);

      // Inspect: entries() returns metadata in central-directory order, and
      // readString(...) decompresses one payload as UTF-8 text.
      {
         ZipFile         zip(zipPath);
         Array<ZipEntry> entries = zip.entries();

         System::out.println("entries  = "_s + entries.length());
         for (sint i = 0_si; i < entries.length(); ++i) {
            System::out.formatln(
               "  name   = {} directory={}"_s,
               entries[i].getName(), entries[i].isDirectory());
         }
         System::out.println("contains = "_s + zip.contains("raw.bin"_s));
         System::out.println("readme   = "_s + zip.readString("docs/readme.txt"_s));
         zip.close();
      }

      // Extract: Zip Slip protection is on by default, existing files are
      // overwritten, and entry timestamps are preserved.
      const File destination(work, "out"_s);

      Zip::unzip(File(zipPath), destination);

      const File   extracted(destination, "docs/readme.txt"_s);
      const String roundTrip(Files::readAllBytes(extracted));

      System::out.println("extracted= "_s + extracted.getPath());
      System::out.println("matches  = "_s + roundTrip.equals(readmeText));

      Files::deleteDirectoryRecursively(work);
   }
};
} // namespace com::example::io::archive

SRISHTI_MAIN(com::example::io::archive::ZipArchiveDemo)
