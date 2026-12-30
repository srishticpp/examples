// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: TreeSet, a sorted navigable set.
//
// TreeSet mirrors java.util.TreeSet: a set that keeps its elements in sorted
// order and adds navigation queries on top of plain set membership. first()/
// last() give the extremes; floor()/ceiling() find the nearest element at or
// below/above a target; headSet()/tailSet() return ordered slices. Iteration is
// always in ascending order.
#include "com/srishticpp/collection/Iterator.hpp"
#include "com/srishticpp/collection/TreeSet.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::TreeSet;
using namespace com::srishticpp::lang;

namespace com::example::collection::sets {

class TreeSetDemo {
public:
   static void main(sunused const Array<String>& args) {
      TreeSet<Integer> scores;

      // Insert out of order; the set sorts as we go.
      scores.add(Integer(50_si));
      scores.add(Integer(20_si));
      scores.add(Integer(80_si));
      scores.add(Integer(40_si));

      String sorted;
      for (const Integer& s : scores) {
         sorted = sorted + " "_s + s.intValue();
      }
      System::out.println("ascending  ="_s + sorted);
      System::out.println("first      = "_s + scores.first().intValue());
      System::out.println("last       = "_s + scores.last().intValue());

      // Nearest-match navigation around a value that is not in the set.
      System::out.println("floor(45)  = "_s + scores.floor(Integer(45_si)).intValue());
      System::out.println("ceiling(45)= "_s + scores.ceiling(Integer(45_si)).intValue());
   }
};
} // namespace com::example::collection::sets

SRISHTI_MAIN(com::example::collection::sets::TreeSetDemo)
