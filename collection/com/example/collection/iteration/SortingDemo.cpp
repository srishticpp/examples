// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: sorting a list (Comparable & Comparator).
//
// This mirrors Java's two sort modes: sort() uses each element's natural
// ordering (its Comparable compareTo, like java.lang.Comparable), while
// sort(Comparator) uses a supplied ordering (like java.util.Comparator). Both
// are available on ArrayList and via the Collections helper.
#include "com/example/collection/iteration/DescendingComparator.hpp"

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/collection/Collections.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::iteration {

class SortingDemo {
public:
   static void main(sunused const Array<String>& args) {
      ArrayList<Integer> nums;

      nums.add(9);
      nums.add(2);
      nums.add(7);
      nums.add(2);
      printList("original "_s, nums);

      // Natural (Comparable) ascending order.
      nums.sort();
      printList("natural  "_s, nums);

      // Custom Comparator: descending order.
      DescendingComparator desc;
      nums.sort(desc);
      printList("descending"_s, nums);

      // Collections::sort is the static-helper equivalent of natural sort().
      Collections::sort(nums);
      printList("collections"_s, nums);
   }

private:
   static void printList(const String& label, ArrayList<Integer>& list) {
      StringBuilder sb;

      sb.append(label).append(": ["_s);
      for (sint i = 0_si; i < list.size(); ++i) {
         if (i > 0_si) {
            sb.append(", "_s);
         }
         sb.append(list.get(i).intValue());
      }
      sb.append("]"_s);
      System::out.println(sb.toString());
   }
};
} // namespace com::example::collection::iteration

SRISHTI_MAIN(com::example::collection::iteration::SortingDemo)
