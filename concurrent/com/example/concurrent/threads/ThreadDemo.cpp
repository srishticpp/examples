// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: starting threads and sharing state safely.
//
// `com::srishticpp::lang::Thread` mirrors java.lang.Thread: you either supply a
// task with `Thread::of([]{...})` (like passing a Runnable) or subclass Thread
// and override run() (like `class Worker extends Thread`). `Atomic` mirrors
// java.util.concurrent.atomic.AtomicInteger for lock-free shared counters.
#include "com/example/concurrent/threads/Counter.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::lang;

namespace com::example::concurrent::threads {

class ThreadDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A shared, thread-safe counter incremented from two different threads.
      Atomic<sint> total{ 0_si };

      // Subclass-based thread. A started thread is owned by a SafePointer, which the
      // running thread shares; `total` is on the stack, so join() before it goes out of scope.
      SafePointer<Counter> worker = SafePointer<Counter>::create(total);

      worker->start();

      // Lambda-target thread: Thread::of wraps the callable as the thread body.
      SafePointer<Thread> lambdaThread = Thread::of([&] {
            for (sint i = 0; i < 1000_si; ++i) {
               total.incrementAndGet();
            }
         });
      lambdaThread->start();

      // Always join so main waits for both threads (program cannot hang or race).
      worker->join();
      lambdaThread->join();

      System::out.println("two threads each added 1000; total = "_s +
                          total.get());
   }
};
} // namespace com::example::concurrent::threads

SRISHTI_MAIN(com::example::concurrent::threads::ThreadDemo)
