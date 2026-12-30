// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: ConcurrentHashMap, a thread-safe map.
//
// ConcurrentHashMap mirrors java.util.concurrent.ConcurrentHashMap: a map
// designed for safe concurrent access from multiple threads. The basic API
// (put / get / containsKey / size) is identical to HashMap; this demo stays
// single-threaded and deterministic to focus on that API.
#include "com/srishticpp/collection/ConcurrentHashMap.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::ConcurrentHashMap;
using namespace com::srishticpp::lang;

namespace com::example::collection::maps {

class ConcurrentHashMapDemo {
public:
   static void main(sunused const Array<String>& args) {
      ConcurrentHashMap<String, Integer> inventory;

      inventory.put("apples"_s, 5);
      inventory.put("pears"_s, 3);

      System::out.println("size          = "_s + inventory.size());
      System::out.println("apples ->     "_s + inventory.get("apples"_s).intValue());
      System::out.println("has pears?    "_s + inventory.containsKey("pears"_s));

      // Iterate over keys (order is unspecified, like HashMap).
      sint total = 0_si;
      for (const auto& v : inventory.values()) {
         total += v.intValue();
      }
      System::out.println("total stock = "_s + total);
   }
};
} // namespace com::example::collection::maps

SRISHTI_MAIN(com::example::collection::maps::ConcurrentHashMapDemo)
