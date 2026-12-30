// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Minimal Srishti Core program: print a line to standard output.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class HelloDemo {
public:
   static void main(sunused const Array<String>& args) {
      System::out.println("Hello from the Srishti C++ SDK!"_s);
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::HelloDemo)
