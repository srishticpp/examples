// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Portable Srishti file code for an app sandbox's three kinds of storage.
#pragma once

#ifndef COM_EXAMPLE_SANDBOX_SANDBOXSTORE_HPP
#define COM_EXAMPLE_SANDBOX_SANDBOXSTORE_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::sandbox {

class SandboxStore final {
public:
  // Records a launch in <supportDir>/launches.log, refreshes a cache file in
  // <cachesDir>, round-trips a temporary file through the default temporary
  // directory, and reports it as screen rows: each "<kind>\t<label>\t<value>",
  // the format SRSResultsView draws.
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> exercise(
    const com::srishticpp::io::File& supportDir, const com::srishticpp::io::File& cachesDir);

  // The file exercise() keeps in `supportDir`.
  static com::srishticpp::io::File launchLog(const com::srishticpp::io::File& supportDir);

private:
  SandboxStore() = delete;
};

} // namespace com::example::sandbox

#endif // COM_EXAMPLE_SANDBOX_SANDBOXSTORE_HPP
