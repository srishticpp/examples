// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Hello Srishti (Android): the part of the app that is ordinary Srishti code.
//
// Nothing here knows about JNI. Keeping the Srishti logic in plain classes and
// the JNI glue in one thin file is what lets the same code build for iOS,
// desktop and tests unchanged.
#pragma once

#ifndef COM_EXAMPLE_HELLO_GREETING_HPP
#define COM_EXAMPLE_HELLO_GREETING_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::hello {

class Greeting final {
public:
  // What the app shows, one row per line of the screen. Each row is
  // "<kind>\t<label>\t<value>", the format ResultsScreen.java draws: see its
  // documentation for the kinds.
  static com::srishticpp::lang::Array<com::srishticpp::lang::String> rows(
    const com::srishticpp::lang::String& deviceAbi);

  // The Android ABI name of this compilation, e.g. "arm64-v8a".
  static com::srishticpp::lang::String compiledAbi();

private:
  Greeting() = delete;
};

} // namespace com::example::hello

#endif // COM_EXAMPLE_HELLO_GREETING_HPP
