// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / lang: the mutable StringBuilder.
//
// StringBuilder mirrors java.lang.StringBuilder: a mutable, chainable buffer
// for assembling text efficiently. Each append() returns the builder itself so
// calls can be fluently chained, and toString() materializes a String.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::lang::basics {

class StringBuilderDemo {
public:
   static void main(sunused const Array<String>& args) {
      String name = "Srishti"_s;

      // append() returns *this, so calls chain in a single expression.
      StringBuilder sb;

      sb.append("Hello, "_s).append(name).append("!"_s);
      System::out.println(sb.toString());

      // The same builder can keep growing; primitives append too.
      StringBuilder report;
      report.append("count="_s)
      .append(3_si)
      .append(", ok="_s)
      .append(true);
      System::out.println(report.toString());
   }
};
} // namespace com::example::lang::basics

SRISHTI_MAIN(com::example::lang::basics::StringBuilderDemo)
