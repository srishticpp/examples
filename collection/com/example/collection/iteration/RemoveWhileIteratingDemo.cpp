// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: removing and replacing while iterating.
//
// Iterator::remove() takes out the element next() last returned, as Java's
// does, without a ConcurrentModificationException; removeIf() does the same
// for every element a predicate accepts; a ListIterator also replaces and
// inserts in place.
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/collection/Iterator.hpp"
#include "com/srishticpp/collection/ListIterator.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::iteration {

class RemoveWhileIteratingDemo {
public:
   static void main(sunused const Array<String>& args) {
      ArrayList<Integer> numbers;

      for (sint i = 1_si; i <= 10_si; ++i) {
         numbers.add(i);
      }

      // Remove through the iterator: the safe way to drop elements mid-walk.
      for (Iterator<Integer> it = numbers.iterator(); it.hasNext(); ) {
         if (it.next().intValue() % 3_si == 0_si) {
            it.remove();
         }
      }
      System::out.println(numbers);   // [1, 2, 4, 5, 7, 8, 10]

      // removeIf: the same, in one call.
      numbers.removeIf([](const Integer& value) {
            return(value.intValue() % 2_si == 0_si);
         });
      System::out.println(numbers);   // [1, 5, 7]

      // A ListIterator replaces the current element and inserts after it.
      for (ListIterator<Integer> it = numbers.listIterator(); it.hasNext(); ) {
         const Integer value = it.next();
         it.set(Integer(value.intValue() * 10_si));
         it.add(Integer(value.intValue() * 10_si + 1_si));
      }
      System::out.println(numbers);   // [10, 11, 50, 51, 70, 71]
   }
};
} // namespace com::example::collection::iteration

SRISHTI_MAIN(com::example::collection::iteration::RemoveWhileIteratingDemo)
