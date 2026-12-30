// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti compute: reduce a container to a scalar or along an axis.
//
// Sum, min, max and mean over a whole container, and along one axis of a
// multi-dimensional one.
#include "com/srishticpp/compute/ReducedDimensions.hpp"
#include "com/srishticpp/compute/Tensor.hpp"
#include "com/srishticpp/compute/Vector.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
using namespace com::srishticpp::compute;
using namespace com::srishticpp::lang;
namespace com::example::compute {

class ReductionDemo {
public:
   static void main(sunused const Array<String>& args) {
      Vector<sint> values = Vector<sint>::of(Array<sint>::of(1_si, 2_si, 3_si, 4_si));

      System::out.println("sum = "_s + values.sum());
      System::out.println("mean = "_s + values.mean());
      System::out.println("argMax = "_s + values.argMax());
      Tensor<sint>    tensor = Tensor<sint>::of(Array<sulong>::of(2_sul, 2_sul), values.toArray());
      Tensor<sdouble> means  = tensor.reduceMean(Array<sulong>::of(1_sul),
                                                 ReducedDimensions::Keep);
      System::out.println("row means = "_s + means);
   }
};
} // namespace com::example::compute
SRISHTI_MAIN(com::example::compute::ReductionDemo)
