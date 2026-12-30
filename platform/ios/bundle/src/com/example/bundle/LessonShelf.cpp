// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/bundle/LessonShelf.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/lang/Arrays.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;

namespace com::example::bundle {

Array<String> LessonShelf::rows(const File& welcome, const File& lessonsDir) {
  DynamicArray<String> rows;
  const Array<String> greetings = Files::readAllLines(welcome);
  rows.add(String::format("section\t{} ({} greetings)\t"_s, welcome.getName(), greetings.length()));
  for (const String& greeting : greetings) {
    rows.add(String::format("row\t\t{}"_s, greeting));
  }

  // Files::list gives no order guarantee; sort by name for a stable report.
  // list() answers null for a directory it cannot read; report it as empty.
  Array<String> names = lessonsDir.list();
  if (names.isNull()) {
    names = Array<String>();
  }
  Arrays::sort(names);
  rows.add(String::format("section\t{}/ ({} files)\t"_s, lessonsDir.getName(), names.length()));
  for (const String& name : names) {
    if (name.endsWith(".txt"_s)) {
      rows.add(String::format("row\t{}\t{}"_s, name,
                              Files::readString(File(lessonsDir, name)).trim()));
    }
  }
  return rows.toArray();
}

} // namespace com::example::bundle
