// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Unicode: case mapping (toUpper / toLower / toTitle).
//
// CaseMapper performs Unicode-aware case conversion, not just ASCII. It knows
// that the German sharp-s expands to "SS" when upper-cased and applies correct
// title-casing word by word -- the kind of behavior you get from ICU's case
// mapping rather than naive per-byte transforms.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/unicode/CaseMapper.hpp"

using com::srishticpp::unicode::CaseMapper;
// lang namespace: String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::unicode {

class CaseMapDemo {
public:
   static void main(sunused const Array<String>& args) {
      System::out.println("upper(istanbul) = "_s + CaseMapper::toUpper("istanbul"_s));
      System::out.println("lower(HELLO)    = "_s + CaseMapper::toLower(u8"HÉLLO"_s));
      System::out.println("title(...)      = "_s + CaseMapper::toTitle("hello world"_s));

      // German sharp-s (ß) upper-cases to a two-letter "SS".
      System::out.println("upper(straße)   = "_s + CaseMapper::toUpper(u8"straße"_s));

      // Case-insensitive comparison folds case before comparing.
      System::out.println("equalsIgnoreCase = "_s
                          + CaseMapper::equalsIgnoreCase("Cafe"_s, "cafe"_s));
   }
};
} // namespace com::example::unicode

SRISHTI_MAIN(com::example::unicode::CaseMapDemo)
