// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: a fixed-size LRU cache with LRUMap.
//
// LRUMap is a LinkedHashMap that evicts the Least Recently Used entry once it
// grows past its maximum size, giving you a bounded cache in one class. Reads
// and writes count as "use", so the entries you touch survive and the stale ones
// fall out automatically -- the standard building block for an in-memory cache.
#include "com/srishticpp/collection/LRUMap.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::LRUMap;
using namespace com::srishticpp::lang;

namespace com::example::collection::maps {

class LRUMapDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Cache holding at most three entries.
      LRUMap<String, String> cache(3_si);

      cache.put("A"_s, "1"_s);
      cache.put("B"_s, "2"_s);
      cache.put("C"_s, "3"_s);

      // Touch A so it becomes most-recently-used; B is now the least recently used.
      cache.get("A"_s);

      // Adding a fourth entry overflows the cache and evicts the LRU entry (B).
      cache.put("D"_s, "4"_s);

      System::out.println("size        = "_s + cache.size());
      System::out.println("isFull      = "_s + cache.isFull());
      System::out.println("contains A  = "_s + cache.containsKey("A"_s));
      System::out.println("contains B  = "_s + cache.containsKey("B"_s)); // evicted
      System::out.println("contains D  = "_s + cache.containsKey("D"_s));
   }
};
} // namespace com::example::collection::maps

SRISHTI_MAIN(com::example::collection::maps::LRUMapDemo)
