// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: getting a result back from a pooled task.
//
// `Callable<Integer>` mirrors java.util.concurrent.Callable<Integer> (a task
// that returns a value) and `Future<Integer>` mirrors Future<Integer>.
// pool.submit(callable) returns a Future, and future.get() blocks until the
// result is ready -- exactly like ExecutorService.submit(...).get() in Java.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/Callable.hpp"
#include "com/srishticpp/concurrent/Executors.hpp"
#include "com/srishticpp/concurrent/Future.hpp"
#include "com/srishticpp/concurrent/ThreadPoolExecutor.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/TimeUnit.hpp"

using com::srishticpp::time::TimeUnit;
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::futures {

class FutureDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<ThreadPoolExecutor> pool = Executors::newFixedThreadPool(2_si);

      // A Callable computes a value off the main thread. Task results are Srishti
      // object types, so the int total is boxed into an Integer on return.
      Callable<Integer> factorial = Callable<Integer>::of([]() -> Integer {
            sint result = 1_si;
            for (sint i = 1_si; i <= 6_si; ++i) {
               result *= i;
            }
            return(result);
         });

      // submit() schedules the work and hands back a Future immediately.
      Future<Integer> future = pool->submit(factorial);

      // get() blocks until the worker has produced the value.
      System::out.println("6! = "_s + future.get().intValue());

      // Drain and stop the pool so the program terminates.
      pool->shutdown();
      pool->awaitTermination(5_sl, TimeUnit::SECONDS);
   }
};
} // namespace com::example::concurrent::futures

SRISHTI_MAIN(com::example::concurrent::futures::FutureDemo)
