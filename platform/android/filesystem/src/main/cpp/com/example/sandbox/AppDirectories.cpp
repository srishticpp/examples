// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/sandbox/AppDirectories.hpp"

#include <stdlib.h>

#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;

namespace com::example::sandbox {

void AppDirectories::install(const String& filesDir, const String& cacheDir) {
  // setenv is the platform call; there is no Srishti API that changes the
  // process environment, and Srishti reads TMPDIR itself.
  if (setenv("TMPDIR", StringBuilder().append(cacheDir).toCString(), 1) != 0 ||
      setenv("HOME", StringBuilder().append(filesDir).toCString(), 1) != 0) {
    throw IllegalStateException("Could not set TMPDIR and HOME for Srishti"_s);
  }
  // The property table may already have been built from the empty
  // environment (by a static initializer, say), so set the properties too.
  System::setProperty("tmp.dir"_s, cacheDir);
  // user.home is a runtime fact, read-only once the host states it. Built
  // after the setenv above, the table already holds filesDir, locked; built
  // before it, from an environment with no HOME, it holds lang's guess, left
  // writable for the application to state its directory -- once.
  if (!System::getProperties().isReadOnly("user.home"_s)) {
    System::setProperty("user.home"_s, filesDir, true);
  }
}

File AppDirectories::files() {
  return File(System::getProperty("user.home"_s));
}

File AppDirectories::cache() {
  return File(System::getProperty("tmp.dir"_s));
}

} // namespace com::example::sandbox
