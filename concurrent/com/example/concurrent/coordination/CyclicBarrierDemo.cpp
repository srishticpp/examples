// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: synchronizing threads in rounds with CyclicBarrier.
//
// `CyclicBarrier` mirrors java.util.concurrent.CyclicBarrier: N threads each
// call await() and all block until the Nth arrives, at which point an optional
// barrier action runs once and everyone is released together. Unlike a latch it
// resets and can be reused for the next round -- hence "cyclic". Here three
// workers march through two rounds, so the barrier action fires exactly twice.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/CyclicBarrier.hpp"
#include "com/srishticpp/concurrent/RunnableTask.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::coordination {

class CyclicBarrierDemo {
public:
   static void main(sunused const Array<String>& args) {
      constexpr sint kParties = 3_si;
      constexpr sint kRounds  = 2_si;

      // The barrier action runs on the last thread to arrive in each round, once all
      // parties are waiting and just before they are released.
      Atomic<sint>  roundsCompleted{ 0_si };
      CyclicBarrier barrier(kParties,
                            RunnableTask([&] {
                                         roundsCompleted.incrementAndGet();
            }));

      SafePointer<Thread> workers[kParties] = { Thread::of([&] {
            }), Thread::of([&]                                 {
            }),
                                                Thread::of([&] {
            }) };

      for (sint w = 0_si; w < kParties; ++w) {
         workers[w] = Thread::of([&] {
               for (sint round = 0_si; round < kRounds; ++round) {
                  // Everyone rendezvous here each round; the barrier reuses itself.
                  barrier.await();
               }
            });
      }
      for (sint w = 0_si; w < kParties; ++w) {
         workers[w]->start();
      }
      for (sint w = 0_si; w < kParties; ++w) {
         workers[w]->join();
      }

      System::out.println("parties per round = "_s + barrier.getParties());
      System::out.println("barrier trips (rounds) = "_s + roundsCompleted.get());
   }
};
} // namespace com::example::concurrent::coordination

SRISHTI_MAIN(com::example::concurrent::coordination::CyclicBarrierDemo)
