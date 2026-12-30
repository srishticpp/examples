// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: LinkedHashMap, an insertion-ordered map.
//
// LinkedHashMap mirrors java.util.LinkedHashMap: a map with HashMap lookup
// performance that additionally remembers the order keys were inserted, so
// iteration replays that order exactly.
#include "com/srishticpp/collection/LinkedHashMap.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::LinkedHashMap;
using namespace com::srishticpp::lang;

namespace com::example::collection::maps {

class LinkedHashMapDemo {
public:
   static void main(sunused const Array<String>& args) {
      LinkedHashMap<String, Integer> order;

      order.put("charlie"_s, 3);
      order.put("alpha"_s, 1);
      order.put("bravo"_s, 2);

      System::out.println("size = "_s + order.size());

      // Iteration replays insertion order: charlie, alpha, bravo.
      for (const auto& entry : order.entrySet()) {
         System::out.formatln("  {} -> {}"_s, entry.getKey(), entry.getValue().intValue());
      }
   }
};
} // namespace com::example::collection::maps

SRISHTI_MAIN(com::example::collection::maps::LinkedHashMapDemo)
