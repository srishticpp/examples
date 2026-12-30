// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti lang: integers with no width limit.
//
// slong overflows silently at 64 bits. BigInteger grows instead, so factorials,
// key material, and accumulated counters stay exact however large they get.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/BigInteger.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::numbers {

class BigIntegerDemo {
public:
   static void main(sunused const Array<String>& args) {
      BigInteger factorial(1_si);

      for (sint i = 2_si; i <= 30_si; ++i) {
         factorial = factorial.multiply(BigInteger(i));
      }
      // 30! is about 2.65e32 -- far past what a 64-bit integer can hold.
      System::out.println("30!      = "_s + factorial.toString());

      const BigInteger big("123456789012345678901234567890"_s);
      System::out.println("sum      = "_s +
                          big.add(BigInteger(1_si)).toString());
      System::out.println("signum   = "_s + big.signum());
      System::out.println("bitLength= "_s + big.bitLength());
   }
};
} // namespace com::example::lang::numbers

SRISHTI_MAIN(com::example::lang::numbers::BigIntegerDemo)
