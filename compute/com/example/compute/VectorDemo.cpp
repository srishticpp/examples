// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti compute: typed vectors and element-wise arithmetic.
//
// Vector<T> is a dense, typed, fixed-length numeric sequence. Operations
// are whole-vector rather than per-element loops, which is what lets the
// backend choose how to execute them.
//
// Integer results are exact; floating results follow the module's
// documented numerical tolerance contract.
#include "com/srishticpp/compute/Vector.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
using namespace com::srishticpp::compute;
using namespace com::srishticpp::lang;
namespace com::example::compute {

class VectorDemo {
public:
   static void main(sunused const Array<String>& args) {
      Vector<sfloat> left  = Vector<sfloat>::of(Array<sfloat>::of(1.0_sf, 2.0_sf, 3.0_sf));
      Vector<sfloat> right = Vector<sfloat>::of(Array<sfloat>::of(4.0_sf, 5.0_sf, 6.0_sf));

      System::out.println("left + right = "_s + left.add(right));
      System::out.println("dot = "_s + left.dot(right));
      System::out.println("normalized = "_s + left.normalize());
      Vector<sfloat> alias = left.slice(0_sul, 2_sul);
      alias.set(0_sul, 10.0_sf);
      System::out.println("shared mutation = "_s + left);
   }
};
} // namespace com::example::compute
SRISHTI_MAIN(com::example::compute::VectorDemo)
