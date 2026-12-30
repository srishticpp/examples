// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: delayed and periodic tasks with a scheduler.
//
// `ScheduledThreadPoolExecutor` mirrors java.util.concurrent's: schedule() runs
// a task once after a delay, scheduleAtFixedRate() repeats it on a fixed period.
// A one-shot value task is submitted as a Callable and its ScheduledFuture::get()
// blocks until the delayed result is ready; a periodic RunnableTask is cancelled
// via its future. shutdown() + awaitTermination() drain the pool so the program
// always terminates.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/Callable.hpp"
#include "com/srishticpp/concurrent/RunnableTask.hpp"
#include "com/srishticpp/concurrent/ScheduledFuture.hpp"
#include "com/srishticpp/concurrent/ScheduledThreadPoolExecutor.hpp"
#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Void.hpp"
#include "com/srishticpp/time/TimeUnit.hpp"

using com::srishticpp::time::TimeUnit;
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::executors {

class ScheduledExecutorDemo {
public:
   static void main(sunused const Array<String>& args) {
      ScheduledThreadPoolExecutor scheduler(1_si);

      // One-shot delayed Callable: runs ~5ms from now and returns a value.
      ScheduledFuture<Integer> delayed = scheduler.schedule(
         Callable<Integer>::of([]() -> Integer {
            return(Integer(42_si));
         }), 5_sl,
         TimeUnit::MILLISECONDS);

      // get() blocks until the delay elapses and the task has produced its result.
      System::out.println("delayed result = "_s + delayed.get().intValue());

      // Periodic task: ticks every 5ms. We let it tick a few times, then cancel it
      // through the future it returned (otherwise it would run forever).
      Atomic<sint>          ticks{ 0_si };
      ScheduledFuture<Void> periodic = scheduler.scheduleAtFixedRate(
         RunnableTask([&] {
            ticks.incrementAndGet();
         }), 0_sl, 5_sl,
         TimeUnit::MILLISECONDS);

      // Spin until we have observed at least three ticks, then stop the repetition.
      while (ticks.get() < 3_si) {
      }
      periodic.cancel(false);

      scheduler.shutdown();
      scheduler.awaitTermination(5_sl, TimeUnit::SECONDS);

      System::out.println("observed at least 3 periodic ticks = "_s +
                          (ticks.get() >= 3_si));
   }
};
} // namespace com::example::concurrent::executors

SRISHTI_MAIN(com::example::concurrent::executors::ScheduledExecutorDemo)
