// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / collection: LinkedList as a list and a deque.
//
// LinkedList mirrors java.util.LinkedList: a doubly-linked sequence that is both
// an indexed List (add/get/set) and a Deque (addFirst/removeLast). It shines
// when you insert and remove at the ends a lot; random get(i) is O(n) because it
// walks the links, so reach for ArrayList when you need fast indexed access.
#include "com/srishticpp/collection/LinkedList.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::collection::LinkedList;
using namespace com::srishticpp::lang;

namespace com::example::collection::lists {

class LinkedListDemo {
public:
   static void main(sunused const Array<String>& args) {
      LinkedList<String> tasks;

      // List-style appends.
      tasks.add("compile"_s);
      tasks.add("test"_s);

      // Deque-style ends: jump the queue at the front, append at the back.
      tasks.offerFirst("fetch"_s);
      tasks.offerLast("deploy"_s);

      System::out.println("size  = "_s + tasks.size());
      System::out.println("first = "_s + tasks.getFirst());
      System::out.println("last  = "_s + tasks.getLast());
      System::out.println("get(1)= "_s + tasks.get(1_si));

      // Drain from the head like a work queue.
      String order;
      while (!tasks.isEmpty()) {
         order = order + " "_s + tasks.pollFirst();
      }
      System::out.println("drain order ="_s + order);
   }
};
} // namespace com::example::collection::lists

SRISHTI_MAIN(com::example::collection::lists::LinkedListDemo)
