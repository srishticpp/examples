// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: waiting and signalling with a Condition.
//
// `Condition` (from `ReentrantLock::newCondition()`) mirrors
// java.util.concurrent.locks.Condition, the modern replacement for
// Object.wait()/notify(). A waiting thread releases the lock while it blocks on
// a predicate; a signalling thread takes the lock, changes state, then calls
// notifyAll() to wake it (like await()/signalAll() in Java).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/Condition.hpp"
#include "com/srishticpp/concurrent/ReentrantLock.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::locks {

class ConditionDemo {
public:
   static void main(sunused const Array<String>& args) {
      ReentrantLock lock;
      Condition     ready = lock.newCondition();
      Atomic<sbool> isReady{ false };

      // Consumer: blocks until the producer signals that data is ready.
      SafePointer<Thread> consumer = Thread::of([&] {
            auto guard = lock.lock();
            // wait() with a predicate guards against spurious wakeups: it re-checks
            // isReady and only proceeds when it becomes true.
            ready.wait(guard, [&] {
               return(isReady.get());
            });
            System::out.println("consumer woke up: data is ready"_s);
         });

      consumer->start();

      // Producer: takes the lock, publishes state, and wakes the waiter.
      SafePointer<Thread> producer = Thread::of([&] {
            auto guard = lock.lock();
            isReady    = true;
            System::out.println("producer signalling readiness"_s);
            ready.notifyAll();
         });
      producer->start();

      // Joining both threads guarantees termination.
      producer->join();
      consumer->join();
      System::out.println("handshake complete"_s);
   }
};
} // namespace com::example::concurrent::locks

SRISHTI_MAIN(com::example::concurrent::locks::ConditionDemo)
