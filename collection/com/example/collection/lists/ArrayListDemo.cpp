// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: ArrayList, a growable sequence.
//
// ArrayList mirrors java.util.ArrayList: an ordered, index-addressable list
// backed by a dynamic array. Add elements with add(), query length with
// size(), and read by position with get(i).
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::ArrayList;
using namespace com::srishticpp::lang;

namespace com::example::collection::lists {

class ArrayListDemo {
public:
   static void main(sunused const Array<String>& args) {
      ArrayList<String> langs;

      langs.add("lang"_s);
      langs.add("io"_s);
      langs.add("util"_s);

      System::out.println("size = "_s + langs.size());

      // Random access by index.
      for (sint i = 0_si; i < langs.size(); ++i) {
         System::out.formatln("  [{}] {}"_s, i, langs.get(i));
      }

      System::out.println("contains 'io' = "_s + langs.contains("io"_s));
   }
};
} // namespace com::example::collection::lists

SRISHTI_MAIN(com::example::collection::lists::ArrayListDemo)
