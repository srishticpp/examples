// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: List::of, Set::of, Map::of and copyOf.
//
// Java 9's immutable factories: a value of its own, not a view, that refuses
// every write. copyOf() freezes what a collection holds now.
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/collection/UnmodifiableList.hpp"
#include "com/srishticpp/collection/UnmodifiableMap.hpp"
#include "com/srishticpp/collection/UnmodifiableSet.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/UnsupportedOperationException.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::lists {

class ImmutableFactoriesDemo {
public:
   static void main(sunused const Array<String>& args) {
      auto primes = List<Integer>::of(2_si, 3_si, 5_si, 7_si);
      auto vowels = Set<String>::of("a"_s, "e"_s, "i"_s, "o"_s, "u"_s);
      auto ports  = Map<String, Integer>::of("http"_s, 80_si, "https"_s, 443_si);

      System::out.println(primes);                    // [2, 3, 5, 7]
      System::out.println(vowels.contains("e"_s));    // true
      System::out.println(ports.get("https"_s));      // 443

      try {
         primes.add(11_si);
      } catch (const UnsupportedOperationException&) {
         System::out.println("primes cannot change"_s);
      }

      ArrayList<String> draft;
      draft.add("intro"_s);
      auto published = List<String>::copyOf(draft);
      draft.add("appendix"_s);
      System::out.println(published);   // [intro]: the copy did not follow the draft
   }
};
} // namespace com::example::collection::lists

SRISHTI_MAIN(com::example::collection::lists::ImmutableFactoriesDemo)
