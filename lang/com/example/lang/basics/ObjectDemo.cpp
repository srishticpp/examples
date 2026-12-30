// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang: extending DefaultObject for value semantics.
//
// DefaultObject is the simplest concrete framework root type, analogous to
// java.lang.Object. By default it uses identity-based equals/hashCode; a value
// type overrides equals(), hashCode() and toString() exactly as you would in
// Java to get content-based equality.
#include "com/example/lang/basics/Point.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class ObjectDemo {
public:
   static void main(sunused const Array<String>& args) {
      Point a(1_si, 2_si);
      Point b(1_si, 2_si);
      Point c(3_si, 4_si);

      // toString gives a readable form.
      System::out.println("a = "_s + a.toString());
      System::out.println("c = "_s + c.toString());

      // Value equality: a and b have the same coordinates.
      System::out.println("a.equals(b) = "_s + a.equals(b));
      System::out.println("a.equals(c) = "_s + a.equals(c));

      // Equal objects produce equal hash codes.
      System::out.println("hash(a)==hash(b) = "_s +
                          (a.hashCode().equals(b.hashCode())));
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::ObjectDemo)
