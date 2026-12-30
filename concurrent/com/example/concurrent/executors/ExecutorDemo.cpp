// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: running tasks on a thread pool.
//
// `ThreadPoolExecutor` mirrors java.util.concurrent.ThreadPoolExecutor and
// `Executors::newFixedThreadPool` mirrors Executors.newFixedThreadPool. Submit
// fire-and-forget work with execute([]{...}) (like ExecutorService.execute),
// then shutdown() + awaitTermination() to drain and stop the pool (so the
// program always terminates instead of leaking worker threads).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/Executors.hpp"
#include "com/srishticpp/concurrent/ThreadPoolExecutor.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/TimeUnit.hpp"

using com::srishticpp::time::TimeUnit;
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::executors {

class ExecutorDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A pool with three worker threads.
      SafePointer<ThreadPoolExecutor> pool = Executors::newFixedThreadPool(3_si);

      Atomic<sint> done{ 0_si };

      // Schedule eight independent void tasks; the pool spreads them over workers.
      for (sint task = 1_si; task <= 8_si; ++task) {
         pool->execute([&] {
               done.incrementAndGet();
            });
      }

      // shutdown() stops accepting work; awaitTermination() blocks until every
      // queued task has finished. The (timeout, unit) overload matches Java.
      pool->shutdown();
      sbool terminated = pool->awaitTermination(5_sl, TimeUnit::SECONDS);

      System::out.println("tasks completed = "_s + done.get());
      System::out.println("pool terminated = "_s +
                          (terminated ? "true"_s : "false"_s));
   }
};
} // namespace com::example::concurrent::executors

SRISHTI_MAIN(com::example::concurrent::executors::ExecutorDemo)
