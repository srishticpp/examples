// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti lang: exact decimal arithmetic for money and other decimal data.
//
// sdouble is binary floating point: 0.1 has no exact representation, so money
// arithmetic drifts. BigDecimal stores an unscaled integer and a scale, so
// "19.95" is exactly 19.95 and stays that way.
//
// Rounding is never implicit. Any operation that could need it -- setScale(),
// divide() on a non-terminating quotient -- makes you name the RoundingMode.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/BigDecimal.hpp"
#include "com/srishticpp/lang/MathContext.hpp"
#include "com/srishticpp/lang/RoundingMode.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::numbers {

class BigDecimalDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Construct from a string, never from a double: BigDecimal(0.1) would
      // capture the binary approximation you are trying to avoid.
      const BigDecimal price("19.95"_s);

      System::out.println("price      = "_s + price.toPlainString());
      System::out.println("x2         = "_s +
                          price.multiply(BigDecimal(2_si)).toPlainString());

      // Scale is part of the value: 20.0 and 20.00 are equal in size but
      // differ in scale, which is what lets you keep "two decimal places".
      System::out.println("scale      = "_s + price.scale());
      System::out.println("1dp HALF_UP= "_s +
                          price.setScale(1_si, RoundingMode::HALF_UP).toString());

      // 1/3 does not terminate, so divide() needs a precision to stop at.
      System::out.println("1/3 to 3sf = "_s +
                          BigDecimal(1_si).divide(BigDecimal(3_si),
                                                  MathContext(3_si)).toString());
   }
};
} // namespace com::example::lang::numbers

SRISHTI_MAIN(com::example::lang::numbers::BigDecimalDemo)
