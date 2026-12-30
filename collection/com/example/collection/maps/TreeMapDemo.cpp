// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: TreeMap, a sorted map.
//
// TreeMap mirrors java.util.TreeMap: a map kept in ascending key order. Unlike
// HashMap, iteration and firstKey()/lastKey() follow the natural ordering of
// the keys, regardless of insertion order.
#include "com/srishticpp/collection/TreeMap.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::TreeMap;
using namespace com::srishticpp::lang;

namespace com::example::collection::maps {

class TreeMapDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Insert deliberately out of order.
      TreeMap<String, Integer> scores;

      scores.put("carol"_s, 30);
      scores.put("alice"_s, 10);
      scores.put("bob"_s, 20);

      System::out.println("firstKey = "_s + scores.firstKey());
      System::out.println("lastKey  = "_s + scores.lastKey());

      // Iteration is in sorted key order: alice, bob, carol.
      for (const auto& key : scores.keySet()) {
         System::out.formatln("  {} -> {}"_s, key, scores.get(key).intValue());
      }
   }
};
} // namespace com::example::collection::maps

SRISHTI_MAIN(com::example::collection::maps::TreeMapDemo)
