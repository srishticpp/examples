// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Unicode: parsing and printing numbers written in any decimal digit set.
//
// BigInteger, BigDecimal and Integer::parseInt read the ASCII digits 0-9 only, because lang knows
// nothing of Unicode. UnicodeNumber stands on either side of them:
// toAsciiDigits() turns Telugu, Devanagari, Arabic-Indic, fullwidth or mixed
// digits into ASCII before parsing (the parse methods do that and call the
// lang parser in one step), and toLocalizedDigits() writes a result in
// the digits of a locale's CLDR numbering system -- the one its "nu" keyword
// names, else the locale's default.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/BigDecimal.hpp"
#include "com/srishticpp/lang/BigInteger.hpp"
#include "com/srishticpp/lang/Locale.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/MathContext.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/unicode/UnicodeNumber.hpp"

using com::srishticpp::unicode::UnicodeNumber;
// lang namespace: BigDecimal, BigInteger, Locale, String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::unicode {

class UnicodeNumberDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Any decimal digit set parses once it is ASCII; signs and the decimal point are left as they are.
      const Array<String> inputs = Array<String>::of(u8"౧౨౩౪౫"_s, u8"१२३४५"_s, u8"١٢٣٤٥"_s, u8"１２３４５"_s,
                                                     u8"౧२٣৪５"_s);

      for (const String& input : inputs) {
         const BigInteger value(UnicodeNumber::toAsciiDigits(input));
         System::out.println(input + " -> "_s + value.toString());
      }

      // The parse methods do the conversion and hand the text to lang's own parser.
      const sint       count  = UnicodeNumber::parseInt(u8"౪౨"_s);
      const BigDecimal amount = UnicodeNumber::parseBigDecimal(u8"-౧౨౩.౪౫"_s);
      const BigDecimal pi     = UnicodeNumber::parseBigDecimal(u8"३.१४१५९"_s, MathContext(3_si));
      System::out.println("count = "_s + String::valueOf(count) + ", pi to 3 digits = "_s + pi.toPlainString());

      // Given a radix, the fullwidth letters Java reads as digits are read too: "ＦＦ" in base 16 is 255.
      const BigInteger mask = UnicodeNumber::parseBigInteger(u8"ＦＦ"_s, 16_si);
      System::out.println("mask = "_s + mask.toString());

      const BigDecimal total = amount.multiply(BigDecimal(2_si));
      System::out.println("amount * 2 = "_s + total.toPlainString());   // -246.90

      // Write the result back in a locale's digits; only the digits change.
      const Array<String> tags = Array<String>::of("te-u-nu-telu"_s, "hi-u-nu-deva"_s, "ar-EG"_s, "te"_s,
                                                   "en-u-nu-roman"_s);
      for (const String& tag : tags) {
         const Locale locale = Locale::forLanguageTag(tag);
         System::out.println(tag + ": "_s + UnicodeNumber::toLocalizedDigits(total.toPlainString(), locale));
      }
      // te defaults to Latin digits in CLDR, and roman is algorithmic, so both print -246.90 unchanged.
   }
};
} // namespace com::example::unicode

SRISHTI_MAIN(com::example::unicode::UnicodeNumberDemo)
