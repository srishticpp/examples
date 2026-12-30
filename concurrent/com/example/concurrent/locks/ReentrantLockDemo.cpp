// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: mutual exclusion with ReentrantLock.
//
// `ReentrantLock` mirrors java.util.concurrent.locks.ReentrantLock. Unlike
// Java's explicit lock()/unlock() in a try/finally, lock() here returns a
// `UniqueLock` RAII guard (similar to `synchronized` blocks): the lock is held
// for the guard's lifetime and released automatically when it goes out of scope.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/ReentrantLock.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::locks {

class ReentrantLockDemo {
public:
   static void main(sunused const Array<String>& args) {
      ReentrantLock lock;

      // A plain (non-atomic) counter, made safe purely by the lock.
      sint counter = 0_si;

      // Create five threads, each adding 200 under the lock.
      constexpr sint      kThreads          = 5_si;
      SafePointer<Thread> workers[kThreads] = {
         Thread::of([&] {
            }), Thread::of([&]{
            }), Thread::of([&]{
            }),
         Thread::of([&] {
            }), Thread::of([&]{
            }) };

      for (sint t = 0; t < kThreads; ++t) {
         workers[t] = Thread::of([&] {
               for (sint i = 0; i < 200_si; ++i) {
                  // Acquire the lock; the guard releases it at end of this scope.
                  auto guard = lock.lock();
                  counter   += 1_si;
               }
            });
      }

      for (sint t = 0; t < kThreads; ++t) {
         workers[t]->start();
      }
      // Join every worker so the program always terminates cleanly.
      for (sint t = 0; t < kThreads; ++t) {
         workers[t]->join();
      }

      System::out.println("5 threads x 200 increments under lock = "_s +
                          counter);
   }
};
} // namespace com::example::concurrent::locks

SRISHTI_MAIN(com::example::concurrent::locks::ReentrantLockDemo)
