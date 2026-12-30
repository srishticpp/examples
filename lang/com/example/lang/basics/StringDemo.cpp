// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang: String value operations.
//
// String stores UTF-8 and offers Java-style text operations. The transformations
// shown here return new values; operator+= can mutate a String instance.
// Indexes and length count bytes, not user-visible Unicode characters.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class StringDemo {
public:
   static void main(sunused const Array<String>& args) {
      String name = "Srishti"_s;

      // length() reports stored bytes; this ASCII input has seven bytes.
      System::out.println("name      = "_s + name);
      System::out.println("length    = "_s + name.length());

      // toUpperCase() returns a new String; name itself is unchanged.
      System::out.println("upper     = "_s + name.toUpperCase());
      System::out.println("original  = "_s + name);

      // substring(begin, end) extracts a half-open range [begin, end).
      System::out.println("substring = "_s + name.substring(0, 4));

      // operator+ concatenates Strings (and appends primitives via conversion).
      String greeting = "Hello, "_s + name + "!"_s;
      System::out.println("concat    = "_s + greeting);
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::StringDemo)
