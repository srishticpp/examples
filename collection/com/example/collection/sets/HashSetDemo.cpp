// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: HashSet, a set of unique elements.
//
// HashSet mirrors java.util.HashSet: an unordered collection that never holds
// duplicates. add() returns false when the element is already present, and
// contains() is an average O(1) membership test -- the go-to structure for
// de-duplication and "have I seen this?" checks.
#include "com/srishticpp/collection/HashSet.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::HashSet;
using namespace com::srishticpp::lang;

namespace com::example::collection::sets {

class HashSetDemo {
public:
   static void main(sunused const Array<String>& args) {
      HashSet<String> tags;

      // add() reports whether the element was actually new.
      System::out.println("add 'io'   = "_s + tags.add("io"_s));
      System::out.println("add 'net'  = "_s + tags.add("net"_s));
      System::out.println("add 'io'   = "_s + tags.add("io"_s)); // duplicate

      System::out.println("size            = "_s + tags.size());
      System::out.println("contains 'net'  = "_s + tags.contains("net"_s));
      System::out.println("contains 'lang' = "_s + tags.contains("lang"_s));

      tags.remove("io"_s);
      System::out.println("after remove 'io', contains 'io' = "_s +
                          tags.contains("io"_s));
   }
};
} // namespace com::example::collection::sets

SRISHTI_MAIN(com::example::collection::sets::HashSetDemo)
