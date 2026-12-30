// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Portable Srishti file code. Nothing here is Android-specific: once
// AppDirectories has pointed Srishti at the sandbox, the same calls work on
// every platform.
#pragma once

#ifndef COM_EXAMPLE_SANDBOX_SANDBOXJOURNAL_HPP
#define COM_EXAMPLE_SANDBOX_SANDBOXJOURNAL_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::sandbox {

class SandboxJournal final {
public:
  // Appends a visit to <filesDir>/journal/visits.txt (so the count grows each
  // time the app starts), creates and removes a temporary file in the cache
  // directory, and reports all of it as screen rows: each is
  // "<kind>\t<label>\t<value>", the format ResultsScreen.java draws.
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> run(
    const com::srishticpp::io::File& filesDir, const com::srishticpp::io::File& cacheDir);

private:
  SandboxJournal() = delete;
};

} // namespace com::example::sandbox

#endif // COM_EXAMPLE_SANDBOX_SANDBOXJOURNAL_HPP
