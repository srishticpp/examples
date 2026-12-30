// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/sandbox/SandboxStore.hpp"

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

File SandboxStore::launchLog(const File& supportDir) {
  return File(supportDir, "launches.log"_s);
}

Array<String> SandboxStore::exercise(const File& supportDir, const File& cachesDir) {
  DynamicArray<String> rows;
  // No setup needed on iOS: the sandbox gives the process HOME (the app's
  // data container) and TMPDIR (its tmp/), and Srishti reads both.
  rows.add(row("section"_s, "What Srishti resolved"_s, String::EMPTY));
  rows.add(row("row"_s, "user.home"_s, System::getProperty("user.home"_s)));
  rows.add(row("row"_s, "tmp.dir"_s, System::getProperty("tmp.dir"_s)));

  // Application Support does not exist until an app creates it.
  Files::createDirectories(supportDir);
  const File log = launchLog(supportDir);
  const sint launches = (Files::exists(log) ? Files::readAllLines(log).length() : 0_si) + 1_si;
  const String line = String::format("launch {}\n"_s, launches);
  Files::writeString(log, Files::exists(log) ? Files::readString(log) + line : line);
  rows.add(row("section"_s, "Application Support (backed up)"_s, String::EMPTY));
  rows.add(row("ok"_s, log.getName(), String::format("{} launch(es)"_s, launches)));

  // Caches: kept between launches but never backed up, and iOS may delete it
  // when storage is low -- only data the app can fetch or rebuild.
  Files::createDirectories(cachesDir);
  const File cached(cachesDir, "last-launch.txt"_s);
  Files::writeString(cached, String::format("launch {}"_s, launches));
  rows.add(row("section"_s, "Caches (re-creatable)"_s, String::EMPTY));
  rows.add(row("ok"_s, cached.getName(), String::format("{} bytes"_s, Files::size(cached))));

  // tmp/: the default temporary directory. The system may empty it whenever
  // the app is not running; delete what you create when done.
  const File scratch = Files::createTempFile("export-"_s, ".tmp"_s);
  Files::writeString(scratch, "about to be shared"_s);
  rows.add(row("section"_s, "tmp (may vanish any time)"_s, String::EMPTY));
  rows.add(row("ok"_s, "Created and deleted"_s, scratch.getName()));
  Files::deleteIfExists(scratch);
  return rows.toArray();
}

} // namespace com::example::sandbox
