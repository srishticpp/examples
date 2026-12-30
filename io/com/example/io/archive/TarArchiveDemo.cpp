// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / io.archive.tar: create, inspect and extract TAR archives.
//
// TarOutputStream writes an archive entry by entry the same way
// ZipOutputStream does: putNextEntry(...) starts an entry and write(...)
// appends its payload. TAR records each entry's size in the header ahead of
// the payload, so an entry with a declared size (TarEntry::setSize) streams
// straight through while an undeclared one is buffered until closeEntry().
// TarFile then lists the entries and reads one payload back, and Tar::untar
// extracts the whole archive with path-traversal protection enabled by
// default. The Tar facade also produces a .tar.gz — gzip is inferred from the
// target name on creation and detected from the archive bytes on extraction.
// Everything is written in a new temporary directory, which the demo
// removes at the end.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/io/archive/tar/Tar.hpp"
#include "com/srishticpp/io/archive/tar/TarFile.hpp"
#include "com/srishticpp/io/archive/tar/TarOutputStream.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::io::archive::tar;
using namespace com::srishticpp::io;
// lang namespace: String, System, Array and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::io::archive {

class TarArchiveDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A new directory with a name of its own, so nothing that exists is overwritten.
      const File   work       = Files::createTempDirectory("srishti-tar-demo-"_s);
      const String tarPath    = File(work, "demo.tar"_s).getPath();
      const String readmeText = "Hello from the Srishti TAR demo"_s;

      // Creation options: a plain .tar here. setCompression(TarCompression::Gzip)
      // would gzip the archive, and setMaxBufferedEntrySize(...) bounds the memory
      // used for entries written without a declared size.
      const TarCreateOptions options = TarCreateOptions::defaults();

      System::out.println("options  = "_s + options.toString());

      // Create the archive entry by entry: a buffered text file (size discovered
      // at closeEntry), a streamed binary file with a declared size, and an
      // explicit directory entry (trailing '/').
      {
         TarOutputStream tar(tarPath, options);

         tar.putNextEntry("docs/readme.txt"_s);
         tar.write(readmeText.getBytes());
         tar.closeEntry();

         const Array<subyte> raw = Array<subyte>::of(1_sub, 2_sub, 3_sub, 4_sub);

         // Declaring the size lets the payload stream straight to the archive
         // instead of buffering; do this for large entries.
         tar.putNextEntry(TarEntry("raw.bin"_s).setSize(raw.length()));
         tar.write(raw);
         tar.closeEntry();

         tar.putNextEntry("empty/"_s);
         tar.close(); // finalizes the open entry and writes the end-of-archive marker
      }
      System::out.println("created  = "_s + tarPath);

      // Inspect: entries() returns metadata in stored order from a single scan,
      // and readString(...) rescans forward to decode one payload as UTF-8 text.
      // TAR is sequential — TarFile is a convenience wrapper, not random access.
      {
         TarFile         tar(tarPath);
         Array<TarEntry> entries = tar.entries();

         System::out.println("entries  = "_s + entries.length());
         for (sint i = 0_si; i < entries.length(); ++i) {
            System::out.formatln(
               "  name   = {} directory={}"_s,
               entries[i].getName(), entries[i].isDirectory());
         }
         System::out.println("contains = "_s + tar.contains("raw.bin"_s));
         System::out.println("readme   = "_s + tar.readString("docs/readme.txt"_s));
         tar.close();
      }

      // Extract: path-traversal protection is on by default, existing files are
      // overwritten, and entry timestamps and permissions are preserved.
      const File destination(work, "out"_s);

      Tar::untar(File(tarPath), destination);

      const File   extracted(destination, "docs/readme.txt"_s);
      const String roundTrip(Files::readAllBytes(extracted));

      System::out.println("extracted= "_s + extracted.getPath());
      System::out.println("matches  = "_s + roundTrip.equals(readmeText));

      // Facade + gzip: a .tar.gz target name selects gzip automatically under the
      // default options, and untar detects gzip from the archive's leading bytes
      // regardless of the file name.
      const String gzPath = File(work, "demo.tar.gz"_s).getPath();
      const File   gzDestination(work, "gz-out"_s);

      Tar::tarDirectory(destination, File(gzPath));
      Tar::untar(File(gzPath), gzDestination);

      const String gzRoundTrip(Files::readAllBytes(File(gzDestination, "docs/readme.txt"_s)));

      System::out.println("gzip     = "_s + gzPath);
      System::out.println("gzMatches= "_s + gzRoundTrip.equals(readmeText));

      Files::deleteDirectoryRecursively(work);
   }
};
} // namespace com::example::io::archive

SRISHTI_MAIN(com::example::io::archive::TarArchiveDemo)
