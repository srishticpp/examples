// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: ArrayDeque as both a stack and a queue.
//
// ArrayDeque mirrors java.util.ArrayDeque: a double-ended queue you can push and
// pop from either end. Use offerLast()/pollFirst() for FIFO queue behaviour, or
// offerFirst()/pollFirst() for LIFO stack behaviour -- one class covers both
// roles without the synchronization overhead of the legacy Stack/LinkedList.
#include "com/srishticpp/collection/ArrayDeque.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::ArrayDeque;
using namespace com::srishticpp::lang;

namespace com::example::collection::queues {

class ArrayDequeDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Queue (FIFO): add at the tail, remove from the head.
      ArrayDeque<Integer> queue;

      queue.offerLast(Integer(1_si));
      queue.offerLast(Integer(2_si));
      queue.offerLast(Integer(3_si));
      System::out.println("queue head = "_s + queue.peekFirst().intValue());
      System::out.formatln(
         "queue poll order: {} {} {}"_s,
         queue.pollFirst().intValue(), queue.pollFirst().intValue(), queue.pollFirst().intValue());

      // Stack (LIFO): push and pop at the same (front) end.
      ArrayDeque<Integer> stack;
      stack.offerFirst(Integer(1_si));
      stack.offerFirst(Integer(2_si));
      stack.offerFirst(Integer(3_si));
      System::out.println("stack top = "_s + stack.peekFirst().intValue());
      System::out.formatln(
         "stack pop order: {} {} {}"_s,
         stack.pollFirst().intValue(), stack.pollFirst().intValue(), stack.pollFirst().intValue());
   }
};
} // namespace com::example::collection::queues

SRISHTI_MAIN(com::example::collection::queues::ArrayDequeDemo)
