// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Android-specific setup: where Srishti puts home-relative and temporary files.
#pragma once

#ifndef COM_EXAMPLE_SANDBOX_APPDIRECTORIES_HPP
#define COM_EXAMPLE_SANDBOX_APPDIRECTORIES_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::sandbox {

class AppDirectories final {
public:
  // Points Srishti at the app's private directories. Call once, from
  // Application.onCreate, before any other Srishti call and before the app
  // starts threads of its own.
  //
  // Android gives an app process no HOME and no TMPDIR. Srishti reads its
  // defaults the way a Linux program does -- TMPDIR, else /tmp -- and an app
  // cannot write /tmp: older releases have none, newer ones keep it for the
  // shell user. Without this, temp-file creation fails. Two layers are set
  // because two layers are read:
  //   * the environment (TMPDIR, HOME), which Files::temporaryDirectory() and
  //     Files::createTempDirectory() consult on every call;
  //   * the system properties "tmp.dir" and "user.home", which Srishti takes
  //     from the environment once, the first time any property is read.
  static void install(const com::srishticpp::lang::String& filesDir,
                      const com::srishticpp::lang::String& cacheDir);

  // The directories install() was given.
  static com::srishticpp::io::File files();
  static com::srishticpp::io::File cache();

private:
  AppDirectories() = delete;
};

} // namespace com::example::sandbox

#endif // COM_EXAMPLE_SANDBOX_APPDIRECTORIES_HPP
