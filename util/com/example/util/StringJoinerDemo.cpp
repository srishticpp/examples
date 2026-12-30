// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / util: building delimited strings.
//
// StringJoiner mirrors java.util.StringJoiner. It joins added pieces with a
// delimiter and can wrap the whole result in a prefix/suffix -- handy for CSV
// rows, argument lists, or "[a, b, c]"-style displays.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/StringJoiner.hpp"

using com::srishticpp::util::StringJoiner;
// lang namespace: String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::util {

class StringJoinerDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Delimiter only: pieces separated by ", ".
      StringJoiner csv(", "_s);

      csv.add("lang"_s).add("io"_s).add("util"_s);
      System::out.println("csv     = "_s + csv.toString());

      // Delimiter with prefix and suffix: produces a bracketed list.
      StringJoiner list(", "_s, "["_s, "]"_s);
      list.add("x"_s).add("y"_s).add("z"_s);
      System::out.println("list    = "_s + list.toString());
   }
};
} // namespace com::example::util

SRISHTI_MAIN(com::example::util::StringJoinerDemo)
