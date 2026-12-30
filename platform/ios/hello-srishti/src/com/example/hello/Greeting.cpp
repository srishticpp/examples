// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/hello/Greeting.hpp"

#include "com/srishticpp/SrishtiVersion.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::hello {

namespace {

String row(const String& kind, const String& label, const String& value) {
  return String::format("{}\t{}\t{}"_s, kind, label, value);
}

} // namespace

Array<String> Greeting::rows(const String& buildTarget) {
  DynamicArray<String> rows;
  rows.add(row("section"_s, "Srishti"_s, String::EMPTY));
  rows.add(row("ok"_s, "Version"_s, com::srishticpp::SrishtiVersion::string()));
  rows.add(row("row"_s, "Built for"_s, buildTarget));
  rows.add(row("section"_s, "System properties"_s, String::EMPTY));
  // os.name is "iPhone OS" on iOS and in the simulator alike. os.version and
  // os.arch come from uname(): the Darwin KERNEL release (not the iOS version
  // the user sees) and the hardware's machine name.
  rows.add(row("row"_s, "os.name"_s, System::getProperty("os.name"_s)));
  rows.add(row("row"_s, "os.version (Darwin kernel)"_s, System::getProperty("os.version"_s)));
  rows.add(row("row"_s, "os.arch"_s, System::getProperty("os.arch"_s)));
  rows.add(row("note"_s, String::EMPTY,
               "Ask UIDevice for the iOS version a user would recognise; "
               "os.version is the kernel's."_s));
  return rows.toArray();
}

} // namespace com::example::hello
