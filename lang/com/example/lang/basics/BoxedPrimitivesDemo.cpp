// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang: boxed primitives Integer and Boolean.
//
// Srishti primitive types are the 's'-prefixed aliases declared in Types.hpp:
//   sbyte, subyte, sshort, sushort, sint, suint, slong, sulong,
//   sfloat, sdouble, sbool, schar.
// Integer and Boolean are the Srishti analogues of java.lang.Integer and
// java.lang.Boolean: object wrappers (boxes) around the primitive types sint and
// sbool. They provide static parse and format helpers, just like Java's parseInt
// / parseBoolean and toString.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Boolean.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class BoxedPrimitivesDemo {
public:
   static void main(sunused const Array<String>& args) {
      // parseInt: text -> primitive sint.
      sint sum = Integer::parseInt("40"_s) + Integer::parseInt("2"_s);

      System::out.println("parseInt sum   = "_s + sum);

      // toString: primitive -> text, including a radix overload.
      System::out.println("toString(255)  = "_s + Integer::toString(255_si));
      System::out.println("toString hex   = "_s + Integer::toString(255_si, 16_si));

      // parseBoolean: only "true" (case-insensitive) parses to true.
      System::out.println("parse 'TRUE'   = "_s + Boolean::parseBoolean("TRUE"_s));
      System::out.println("parse 'yes'    = "_s + Boolean::parseBoolean("yes"_s));

      // Boolean::toString formats a primitive sbool.
      System::out.println("Boolean::toString(false) = "_s + Boolean::toString(false));
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::BoxedPrimitivesDemo)
