// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: bounding concurrency with a Semaphore.
//
// `Semaphore` mirrors java.util.concurrent.Semaphore: it hands out a fixed
// number of permits. acquire() blocks until a permit is free and release()
// returns one, so at most N threads run the guarded section at once -- the
// classic way to throttle access to a limited resource (a connection pool, a
// rate-limited API). Here five workers share two permits; all five still finish,
// they just take turns.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/Semaphore.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using com::srishticpp::concurrent::Semaphore;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::coordination {

class SemaphoreDemo {
public:
   static void main(sunused const Array<String>& args) {
      constexpr sint kWorkers = 5_si;
      Semaphore      gate(2_si); // at most two workers in the guarded section at a time
      Atomic<sint>   completed{ 0_si };

      SafePointer<Thread> workers[kWorkers] = { Thread::of([&] {
            }), Thread::of([&]                                 {
            }),
                                                Thread::of([&] {
            }), Thread::of([&]                                 {
            }),
                                                Thread::of([&] {
            }) };

      for (sint w = 0_si; w < kWorkers; ++w) {
         workers[w] = Thread::of([&] {
               gate.acquire(); // blocks here until a permit is available
               completed.incrementAndGet();
               gate.release(); // hand the permit back to the next waiting worker
            });
      }
      for (sint w = 0_si; w < kWorkers; ++w) {
         workers[w]->start();
      }
      for (sint w = 0_si; w < kWorkers; ++w) {
         workers[w]->join();
      }

      System::out.println("workers completed = "_s + completed.get());
      // After every acquire() was matched by a release(), all permits are free again.
      System::out.println("permits available = "_s + gate.availablePermits());
   }
};
} // namespace com::example::concurrent::coordination

SRISHTI_MAIN(com::example::concurrent::coordination::SemaphoreDemo)
