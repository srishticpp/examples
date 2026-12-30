// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Portable Srishti code behind SRSTextTools. Nothing here includes an Apple
// header.
#pragma once

#ifndef COM_EXAMPLE_INTEGRATION_TEXTSERVICE_HPP
#define COM_EXAMPLE_INTEGRATION_TEXTSERVICE_HPP

#include "com/srishticpp/lang/String.hpp"

namespace com::example::integration {

class TextService final {
public:
  // Trims `text` and describes it: characters and UTF-8 bytes.
  static com::srishticpp::lang::String describe(const com::srishticpp::lang::String& text);

  // A positive whole number. Throws IllegalArgumentException otherwise.
  static com::srishticpp::lang::sint parseQuantity(const com::srishticpp::lang::String& text);

private:
  TextService() = delete;
};

} // namespace com::example::integration

#endif // COM_EXAMPLE_INTEGRATION_TEXTSERVICE_HPP
