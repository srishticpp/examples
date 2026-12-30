// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: computeIfAbsent, merge and the other Java 8 map methods.
//
// merge() counts, computeIfAbsent() builds a value the first time a key is
// seen, getOrDefault() reads with a fallback, and forEach() walks the
// mappings. On a ConcurrentHashMap each of these is atomic.
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/collection/TreeMap.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::maps {

class MapComputeDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Array<String> words = Array<String>::of("apple"_s, "avocado"_s, "banana"_s, "apple"_s, "cherry"_s);

      // merge: put 1 the first time, add 1 every time after.
      TreeMap<String, Integer> counts;

      for (const String& word : words) {
         counts.merge(word, Integer(1_si), [](const Integer& current, const Integer& one) {
               return(Integer(current.intValue() + one.intValue()));
            });
      }
      System::out.println(counts);   // {apple=2, avocado=1, banana=1, cherry=1}

      // computeIfAbsent: make the list for a letter once, then add to it.
      TreeMap<String, ArrayList<String> > byLetter;
      for (const String& word : words) {
         byLetter.computeIfAbsent(word.substring(0_si, 1_si), [](const String&) {
               return(ArrayList<String>());
            }).add(word);
      }
      System::out.println(byLetter);   // {a=[apple, avocado, apple], b=[banana], c=[cherry]}

      System::out.println(counts.getOrDefault("durian"_s, Integer(0_si)));   // 0
      counts.putIfAbsent("apple"_s, Integer(99_si));                         // apple is present: unchanged

      counts.forEach([](const String& word, const Integer& count) {
            System::out.formatln("{} x{}"_s, word, count);
         });
   }
};
} // namespace com::example::collection::maps

SRISHTI_MAIN(com::example::collection::maps::MapComputeDemo)
