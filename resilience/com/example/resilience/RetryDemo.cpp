// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti resilience: retry a failing call with exponential backoff.
//
// A RetryPolicy is declared once and then wraps any callable. Two things make
// it safe to use widely: it retries only the exception types you name, and it
// backs off between attempts instead of hammering a service that is already
// struggling.
//
// retryOn<E>() opts a type in; ignore<E>() opts one out. An exception that is
// neither propagates immediately -- retrying a bad argument would never help.
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/resilience/retry/ExponentialBackoff.hpp"
#include "com/srishticpp/resilience/retry/RetryPolicy.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::resilience::retry;
using namespace com::srishticpp::time;

namespace com::example::resilience {

class RetryDemo {
public:
   static void main(sunused const Array<String>& args) {
      RetryPolicy retry = RetryPolicy::builder("inventory"_s)
                          .maxAttempts(4_si)
                          .retryOn<IllegalStateException>()
                          // A bad argument is not transient, so never retry it.
                          .ignore<IllegalArgumentException>()
                          .backoff(SafePointer<ExponentialBackoff>::create(
                                      Duration::ofMillis(10_sl),
                                      Duration::ofMillis(100_sl)))
                          .build();

      // Fails twice, then succeeds -- the shape of a transient outage.
      sint          attempts = 0_si;
      const Integer result   = retry.execute<Integer>(Function<Integer()>(
                                                         [&attempts] {
            ++attempts;
            System::out.println("  attempt "_s + attempts);
            if (attempts < 3_si) {
               throw IllegalStateException("inventory service unavailable"_s);
            }
            return(Integer(42_si));
         }));

      System::out.println("result   = "_s + result);
      System::out.println("attempts = "_s + attempts);

      // An ignored exception is not retried: one attempt, then it propagates.
      sint badCalls = 0_si;
      try {
         (void)retry.execute<Integer>(Function<Integer()>([&badCalls]() -> Integer {
               ++badCalls;
               throw IllegalArgumentException("sku must not be empty"_s);
            }));
      } catch (const IllegalArgumentException& failure) {
         System::out.formatln("not retried after {} call: {}"_s, badCalls, failure.getMessage());
      }
   }
};
} // namespace com::example::resilience

SRISHTI_MAIN(com::example::resilience::RetryDemo)
