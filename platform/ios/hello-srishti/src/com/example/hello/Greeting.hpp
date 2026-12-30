// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Hello Srishti (iOS): the part of the app that is ordinary Srishti code.
//
// Nothing here knows about UIKit or Objective-C. Keeping Srishti logic in
// plain C++ classes and the Objective-C++ glue in .mm files is what lets the
// same code build for Android, desktop and tests unchanged.
#pragma once

#ifndef COM_EXAMPLE_HELLO_GREETING_HPP
#define COM_EXAMPLE_HELLO_GREETING_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::hello {

class Greeting final {
public:
  // What the app shows, one row per line of the screen. Each row is
  // "<kind>\t<label>\t<value>", the format SRSResultsView draws: see its
  // header for the kinds. `buildTarget` is "iOS device" or "iOS Simulator".
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> rows(
    const com::srishticpp::lang::String& buildTarget);

private:
  Greeting() = delete;
};

} // namespace com::example::hello

#endif // COM_EXAMPLE_HELLO_GREETING_HPP
