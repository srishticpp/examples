// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: divide-and-conquer with fork/join.
//
// `RecursiveTask<V>` mirrors java.util.concurrent.RecursiveTask: override
// compute() to either solve a small piece directly or split the work, fork() a
// subtask to run asynchronously, compute the other half, then join() the forked
// result. Async fork() requires the subtask to be owned by a SafePointer so the
// worker can keep it alive until join() observes completion. Here we sum 1..16
// in parallel; the answer is the deterministic 136.
#include "com/example/concurrent/executors/SumTask.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using com::srishticpp::concurrent::RecursiveTask;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::executors {

class ForkJoinDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SumTask> root = SafePointer<SumTask>::create(1_si, 16_si);

      // fork() then join() drives the whole computation on the fork/join workers.
      const Integer total = root->fork().join();

      System::out.println("parallel sum 1..16 = "_s + total.intValue());
   }
};
} // namespace com::example::concurrent::executors

SRISHTI_MAIN(com::example::concurrent::executors::ForkJoinDemo)
