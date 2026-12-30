// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / concurrent: promises with CompletableFuture.
//
// `CompletableFuture<Integer>` mirrors java.util.concurrent.CompletableFuture.
// Unlike a plain Future, it is a *promise* you can fulfil yourself: construct an
// incomplete future, hand it to another thread, and call complete(value) when
// ready -- like CompletableFuture.complete(...). supplyAsync([]{...}) runs a
// supplier on a background thread, like CompletableFuture.supplyAsync(...).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using com::srishticpp::concurrent::CompletableFuture;
using namespace com::srishticpp::lang;

namespace com::example::concurrent::futures {

class CompletableFutureDemo {
public:
   static void main(sunused const Array<String>& args) {
      // 1) Manual completion: a producer thread fulfils the promise; main get()s it.
      CompletableFuture<Integer> promise;
      SafePointer<Thread>        producer = Thread::of([&] {
            // complete() returns true the first time the value is set.
            promise.complete(Integer(42_si));
         });

      producer->start();
      // get() blocks until the producer completes the future.
      System::out.println("manually completed value = "_s +
                          promise.get().intValue());
      producer->join();

      // 2) supplyAsync: the framework runs the supplier on a background thread and
      // completes the returned future with its result.
      CompletableFuture<Integer> async =
         CompletableFuture<Integer>::supplyAsync([]() -> Integer {
            sint sum = 0_si;
            for (sint i = 1_si; i <= 100_si; ++i) {
               sum += i;
            }
            return(sum);
         });
      System::out.println("supplyAsync sum 1..100 = "_s +
                          async.get().intValue());
   }
};
} // namespace com::example::concurrent::futures

SRISHTI_MAIN(com::example::concurrent::futures::CompletableFutureDemo)
