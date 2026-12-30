// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: HashMap, key -> value lookups.
//
// HashMap mirrors java.util.HashMap: an unordered map from keys to values with
// average O(1) put / get / containsKey. Values here are the boxed Integer type,
// constructed implicitly from an int literal.
#include "com/srishticpp/collection/HashMap.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::HashMap;
using namespace com::srishticpp::lang;

namespace com::example::collection::maps {

class HashMapDemo {
public:
   static void main(sunused const Array<String>& args) {
      HashMap<String, Integer> counts;

      counts.put("lang"_s, 42);
      counts.put("io"_s, 7);

      System::out.println("size       = "_s + counts.size());
      System::out.println("lang  ->   "_s + counts.get("lang"_s).intValue());
      System::out.println("has io?    "_s + counts.containsKey("io"_s));
      System::out.println("has net?   "_s + counts.containsKey("net"_s));
   }
};
} // namespace com::example::collection::maps

SRISHTI_MAIN(com::example::collection::maps::HashMapDemo)
