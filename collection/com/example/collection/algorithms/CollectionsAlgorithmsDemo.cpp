// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: the Collections algorithms.
//
// java.util.Collections' algorithms over any List: swap, rotate, a seeded
// shuffle that permutes as Java's does, frequency, natural-order max and min,
// sub-list search, and nCopies.
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/collection/Collections.hpp"
#include "com/srishticpp/collection/HashSet.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/Random.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;
using com::srishticpp::util::Random;

namespace com::example::collection::algorithms {

class CollectionsAlgorithmsDemo {
public:
   static void main(sunused const Array<String>& args) {
      ArrayList<Integer> numbers;

      for (sint i = 0_si; i < 10_si; ++i) {
         numbers.add(i);
      }

      Collections::swap(numbers, 0_si, 9_si);
      System::out.println(numbers);   // [9, 1, 2, 3, 4, 5, 6, 7, 8, 0]
      Collections::rotate(numbers, 2_si);
      System::out.println(numbers);   // [8, 0, 9, 1, 2, 3, 4, 5, 6, 7]

      Collections::sort(numbers);
      Random seeded(42_sl);
      Collections::shuffle(numbers, seeded);
      System::out.println(numbers);   // [4, 6, 2, 1, 7, 9, 8, 5, 3, 0], as Java gives

      System::out.println(Collections::max(numbers));   // 9
      System::out.println(Collections::min(numbers));   // 0

      ArrayList<String> words;
      Collections::addAll(words, "to"_s, "be"_s, "or"_s, "not"_s, "to"_s, "be"_s);
      System::out.println(Collections::frequency(words, "to"_s));   // 2

      ArrayList<String> phrase;
      Collections::addAll(phrase, "to"_s, "be"_s);
      System::out.println(Collections::lastIndexOfSubList(words, phrase));   // 4

      HashSet<String> stopWords;
      Collections::addAll(stopWords, "a"_s, "the"_s);
      System::out.println(Collections::disjoint(words, stopWords));   // true

      System::out.println(Collections::nCopies(3_si, "-"_s));   // [-, -, -]
   }
};
} // namespace com::example::collection::algorithms

SRISHTI_MAIN(com::example::collection::algorithms::CollectionsAlgorithmsDemo)
