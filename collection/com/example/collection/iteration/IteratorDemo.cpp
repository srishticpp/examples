// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: the uniform Iterator.
//
// Iterator mirrors java.util.Iterator: a uniform way to walk any collection
// using hasNext() and next(). The same loop shape works for an ArrayList here
// and for any other collection type.
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/collection/Iterator.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::iteration {

class IteratorDemo {
public:
   static void main(sunused const Array<String>& args) {
      ArrayList<String> steps;

      steps.add("fetch"_s);
      steps.add("parse"_s);
      steps.add("store"_s);

      // Explicit iterator: ask hasNext(), advance with next().
      Iterator<String> it = steps.iterator();
      sint             n  = 1_si;
      while (it.hasNext()) {
         System::out.formatln("step {}: {}"_s, n, it.next());
         ++n;
      }

      // Range-based for is the idiomatic shorthand over the same iterator.
      System::out.println("--- range-for ---"_s);
      for (const String& s : steps) {
         System::out.println("  "_s + s);
      }
   }
};
} // namespace com::example::collection::iteration

SRISHTI_MAIN(com::example::collection::iteration::IteratorDemo)
