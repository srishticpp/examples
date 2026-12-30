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

Array<String> Greeting::rows(const String& deviceAbi) {
  DynamicArray<String> rows;
  rows.add(row("section"_s, "Srishti"_s, String::EMPTY));
  rows.add(row("ok"_s, "Version"_s, com::srishticpp::SrishtiVersion::string()));
  rows.add(row("section"_s, "This device"_s, String::EMPTY));
  // os.name is "Linux" on Android: Srishti uses its Linux platform layer
  // there. os.arch is the KERNEL's machine (aarch64 on a 64-bit ARM phone),
  // which is why the compiled ABI is reported separately.
  rows.add(row("row"_s, "os.name"_s, System::getProperty("os.name"_s)));
  rows.add(row("row"_s, "os.arch (kernel)"_s, System::getProperty("os.arch"_s)));
  rows.add(row("section"_s, "Native library"_s, String::EMPTY));
  rows.add(row("row"_s, "Compiled for ABI"_s, compiledAbi()));
  rows.add(row("row"_s, "Device's preferred ABI"_s, deviceAbi));
  rows.add(row("note"_s, String::EMPTY,
               "The two ABIs differ when the installer picked a secondary one, "
               "such as armeabi-v7a on a 64-bit ARM device."_s));
  return rows.toArray();
}

String Greeting::compiledAbi() {
#if defined(__aarch64__)
  return "arm64-v8a"_s;
#elif defined(__arm__)
  return "armeabi-v7a"_s;
#elif defined(__x86_64__)
  return "x86_64"_s;
#else
  // Not an ABI the Srishti Android add-on ships libraries for.
  return "unsupported"_s;
#endif
}

} // namespace com::example::hello
