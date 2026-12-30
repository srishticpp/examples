// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/integration/TextService.hpp"

#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/NumberFormatException.hpp"

using namespace com::srishticpp::lang;

namespace com::example::integration {

String TextService::describe(const String& text) {
  // Srishti strings are UTF-8, and length() counts bytes; codePointCount()
  // counts characters. NSString.length counts UTF-16 units and Swift's
  // String.count counts grapheme clusters -- four answers for one emoji
  // sequence -- so pass counts, not indexes, across the bridge.
  const String trimmed = text.trim();
  return String::format("\"{}\": {} characters, {} UTF-8 bytes"_s,
                        trimmed, trimmed.codePointCount(), trimmed.length());
}

sint TextService::parseQuantity(const String& text) {
  sint value = 0_si;
  try {
    value = Integer::parseInt(text.trim());
  } catch (const NumberFormatException&) {
    throw IllegalArgumentException(String::format("Not a whole number [text=\"{}\"]"_s, text));
  }
  if (value <= 0_si) {
    throw IllegalArgumentException(String::format("Quantity must be positive [value={}]"_s, value));
  }
  return value;
}

} // namespace com::example::integration
