// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti compute: n-dimensional tensors, transposition, and broadcasting.
//
// Broadcasting stretches a smaller shape across a larger one without
// copying the data, which is how element-wise operations on mismatched but
// compatible shapes stay cheap.
#include "com/srishticpp/compute/Tensor.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
using namespace com::srishticpp::compute;
using namespace com::srishticpp::lang;
namespace com::example::compute {

class TensorDemo {
public:
   static void main(sunused const Array<String>& args) {
      Tensor<sint> tensor = Tensor<sint>::of(Array<sulong>::of(2_sul, 2_sul),
                                             Array<sint>::of(1_si, 2_si, 3_si, 4_si));
      Tensor<sint> transposed = tensor.transpose(Array<sulong>::of(1_sul, 0_sul));
      Tensor<sint> broadcast  = Tensor<sint>::of(
         Array<sulong>::of(1_sul, 2_sul), Array<sint>::of(10_si, 20_si)).broadcast(
         Array<sulong>::of(3_sul, 2_sul));

      System::out.println("tensor = "_s + tensor);
      System::out.println("transpose = "_s + transposed);
      System::out.println("broadcast = "_s + broadcast);
      System::out.println("axis sum = "_s +
                          tensor.reduceSum(Array<sulong>::of(1_sul)));
   }
};
} // namespace com::example::compute
SRISHTI_MAIN(com::example::compute::TensorDemo)
