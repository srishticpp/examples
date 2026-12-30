// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/sandbox/SandboxJournal.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;

namespace com::example::sandbox {

namespace {

String row(const String& kind, const String& label, const String& value) {
  return String::format("{}\t{}\t{}"_s, kind, label, value);
}

} // namespace

Array<String> SandboxJournal::run(const File& filesDir, const File& cacheDir) {
  DynamicArray<String> rows;
  rows.add(row("section"_s, "What Srishti resolved"_s, String::EMPTY));
  rows.add(row("row"_s, "user.home"_s, System::getProperty("user.home"_s)));
  rows.add(row("row"_s, "tmp.dir"_s, System::getProperty("tmp.dir"_s)));
  rows.add(row("row"_s, "Files::temporaryDirectory()"_s, Files::temporaryDirectory().getPath()));

  // Persistent data: private to the app, kept across launches and updates,
  // removed on uninstall.
  const File journalDir = Files::createDirectories(File(filesDir, "journal"_s));
  const File visits(journalDir, "visits.txt"_s);
  const sint previous = Files::exists(visits) ? Files::readAllLines(visits).length() : 0_si;
  const String entry = String::format("visit {}\n"_s, previous + 1_si);
  Files::writeString(visits, Files::exists(visits) ? Files::readString(visits) + entry : entry);
  rows.add(row("section"_s, "Files directory (persistent)"_s, String::EMPTY));
  rows.add(row("ok"_s, "journal/visits.txt"_s,
               String::format("{} visit(s), {} bytes"_s, previous + 1_si, Files::size(visits))));
  rows.add(row("row"_s, "Full path"_s, visits.getPath()));

  // Temporary data: the explicit-directory overload says where it goes; the
  // two-argument one would use tmp.dir, which AppDirectories set to the same
  // place.
  const File scratch = Files::createTempFile(cacheDir, "upload-"_s, ".tmp"_s);
  Files::writeString(scratch, "staged for upload"_s);
  rows.add(row("section"_s, "Cache directory (temporary)"_s, String::EMPTY));
  rows.add(row("ok"_s, "Created and deleted"_s,
               String::format("{} ({} bytes)"_s, scratch.getName(), Files::size(scratch))));
  Files::deleteIfExists(scratch);

  rows.add(row("section"_s, "Files in journal/"_s, String::EMPTY));
  for (const File& file : Files::list(journalDir)) {
    rows.add(row("row"_s, file.getName(), String::format("{} bytes"_s, file.length())));
  }
  rows.add(row("note"_s, String::EMPTY,
               "Android gives an app no HOME or TMPDIR, and it cannot write /tmp: "
               "SrishtiApplication sets both before any of this runs."_s));
  return rows.toArray();
}

} // namespace com::example::sandbox
