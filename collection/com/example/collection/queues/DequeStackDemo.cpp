// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: a Deque as a stack and as a queue.
//
// Java's advice holds here too: use ArrayDeque, not a legacy Stack. push()
// and pop() work at the front, addLast() and pollFirst() make a queue, and
// descendingIterator() walks from the back.
#include "com/srishticpp/collection/ArrayDeque.hpp"
#include "com/srishticpp/collection/Iterator.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::collection;
using namespace com::srishticpp::lang;

namespace com::example::collection::queues {

class DequeStackDemo {
public:
   static void main(sunused const Array<String>& args) {
      // As a stack: last in, first out.
      ArrayDeque<String> undo;

      undo.push("type a"_s);
      undo.push("type b"_s);
      undo.push("delete"_s);
      System::out.println(undo.peek());   // delete
      System::out.println(undo.pop());    // delete
      System::out.println(undo);          // [type b, type a]

      // As a queue: first in, first out.
      ArrayDeque<String> jobs;
      jobs.addLast("first"_s);
      jobs.addLast("second"_s);
      jobs.addFirst("urgent"_s);
      System::out.println(jobs.pollFirst());   // urgent

      // From the back.
      for (Iterator<String> it = jobs.descendingIterator(); it.hasNext(); ) {
         System::out.println("  "_s + it.next());   // second, then first
      }
   }
};
} // namespace com::example::collection::queues

SRISHTI_MAIN(com::example::collection::queues::DequeStackDemo)
