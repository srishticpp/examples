// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: waiting for a group of tasks with CountDownLatch.
//
// `CountDownLatch` mirrors java.util.concurrent.CountDownLatch: a one-shot
// counter that starts at N. Each worker calls countDown() when finished, and a
// thread blocked in await() proceeds only once the count reaches zero -- the
// classic "wait for all workers to be ready/done" barrier. The latch guarantees
// main never proceeds early and never hangs (each worker counts down exactly).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using com::srishticpp::concurrent::CountDownLatch;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::coordination {

class CountDownLatchDemo {
public:
   static void main(sunused const Array<String>& args) {
      constexpr sint kWorkers = 4_si;

      // Latch initialised to the number of workers we will wait for.
      CountDownLatch latch(static_cast<slong>(kWorkers));
      Atomic<sint>   completed{ 0_si };

      SafePointer<Thread> workers[kWorkers] = { Thread::of([&] {
            }), Thread::of([&]                                 {
            }),
                                                Thread::of([&] {
            }), Thread::of([&]                                 {
            }) };

      for (sint w = 0_si; w < kWorkers; ++w) {
         workers[w] = Thread::of([&] {
               completed.incrementAndGet();
               // Signal that this worker is done; this is its only countdown.
               latch.countDown();
            });
      }
      for (sint w = 0_si; w < kWorkers; ++w) {
         workers[w]->start();
      }

      // Block until all four workers have counted down.
      latch.await();
      System::out.println("all workers finished; completed = "_s +
                          completed.get());

      // Join to release thread resources cleanly before exit.
      for (sint w = 0_si; w < kWorkers; ++w) {
         workers[w]->join();
      }
   }
};
} // namespace com::example::concurrent::coordination

SRISHTI_MAIN(com::example::concurrent::coordination::CountDownLatchDemo)
