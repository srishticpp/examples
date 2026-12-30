// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti math: element-wise arithmetic and distances over numeric arrays.
//
// ArrayMath works on whole Array<sdouble> values rather than making the caller
// write index loops, so the intent -- "add these two vectors" -- survives in
// the code. Use it for small numeric work; reach for the compute module when
// the data is large enough to want a backend.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/math/ArrayMath.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::math;

namespace com::example::math {

class ArrayMathDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Array<sdouble> a = Array<sdouble>::of(1.0_sd, 2.0_sd, 3.0_sd);
      const Array<sdouble> b = Array<sdouble>::of(4.0_sd, 5.0_sd, 6.0_sd);

      print("a + b   "_s, ArrayMath::ebeAdd(a, b));
      print("a * b   "_s, ArrayMath::ebeMultiply(a, b));
      print("a * 10  "_s, ArrayMath::scale(10.0_sd, a));

      // Three different senses of "how far apart": Euclidean, taxicab, and
      // the largest single-axis difference.
      System::out.println("euclidean = "_s + ArrayMath::distance(a, b));
      System::out.println("manhattan = "_s + ArrayMath::distance1(a, b));
      System::out.println("chebyshev = "_s + ArrayMath::distanceInf(a, b));
   }

private:
   static void print(const String& label, const Array<sdouble>& values) {
      String line = label + "= ["_s;

      for (sint i = 0_si; i < values.length(); ++i) {
         line = line + (i > 0_si ? ", "_s : ""_s) + values[i];
      }
      System::out.println(line + "]"_s);
   }
};
} // namespace com::example::math

SRISHTI_MAIN(com::example::math::ArrayMathDemo)
