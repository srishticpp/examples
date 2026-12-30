// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti compute: matrices, multiplication, and transposition.
//
// Matrix<T> carries its shape, so a dimension mismatch is an error you get
// from the call rather than a silently wrong result.
#include "com/srishticpp/compute/Matrix.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
using namespace com::srishticpp::compute;
using namespace com::srishticpp::lang;
namespace com::example::compute {

class MatrixDemo {
public:
   static void main(sunused const Array<String>& args) {
      Matrix<sfloat> matrix = Matrix<sfloat>::of(2_sul, 2_sul,
                                                 Array<sfloat>::of(4.0_sf, 7.0_sf, 2.0_sf, 6.0_sf));

      System::out.println("matrix = "_s + matrix);
      System::out.println("transpose = "_s + matrix.transpose());
      System::out.println("determinant = "_s + matrix.determinant());
      System::out.println("inverse = "_s + matrix.inverse());
      System::out.println("matrix * identity = "_s +
                          matrix.matmul(Matrix<sfloat>::identity(2_sul)));
   }
};
} // namespace com::example::compute
SRISHTI_MAIN(com::example::compute::MatrixDemo)
