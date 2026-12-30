// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti resilience: stop calling a service that is already failing.
//
// Retrying a dead dependency makes the outage worse: every caller piles more
// load onto it and waits out its timeout before failing anyway. A circuit
// breaker watches the recent call history and, once the failure rate crosses
// the threshold, OPENS -- rejecting calls immediately instead of making them.
//
// Three states, and the middle one is the interesting one:
//   CLOSED     calls pass through, outcomes are recorded
//   OPEN       calls are rejected at once, without touching the dependency
//   HALF_OPEN  a few trial calls decide whether to close again
//
// minimumNumberOfCalls exists so the breaker does not open on the first
// failure of a quiet service: it needs enough evidence first.
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/resilience/circuitbreaker/CircuitBreaker.hpp"
#include "com/srishticpp/resilience/circuitbreaker/CircuitBreakerConfig.hpp"
#include "com/srishticpp/resilience/circuitbreaker/CircuitBreakerOpenException.hpp"
#include "com/srishticpp/resilience/circuitbreaker/CircuitBreakerState.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::resilience::circuitbreaker;

namespace com::example::resilience {

class CircuitBreakerDemo {
public:
   static void main(sunused const Array<String>& args) {
      CircuitBreaker breaker =
         CircuitBreaker::of("inventory"_s,
                            CircuitBreakerConfig::builder()
                            .minimumNumberOfCalls(4_si)
                            .slidingWindowSize(4_si)
                            .failureRateThreshold(50.0_sd)
                            .build());

      System::out.println("initial state = "_s + describe(breaker));

      // A healthy call passes straight through and is recorded as a success.
      const Integer value = breaker.execute<Integer>(
         Function<Integer()>([] {
            return(Integer(42_si));
         }));
      System::out.formatln(
         "healthy call  = {}, successes={}"_s,
         value, breaker.getMetrics().getSuccessfulCalls());

      // Now fail enough calls to cross the threshold.
      for (sint i = 0_si; i < 4_si; ++i) {
         try {
            (void)breaker.execute<Integer>(Function<Integer()>([]() -> Integer {
                  throw IllegalStateException("inventory is down"_s);
               }));
         } catch (const CircuitBreakerOpenException&) {
            System::out.println("  call "_s + i + ": rejected without calling"_s);
            continue;
         } catch (const IllegalStateException&) {
            System::out.println("  call "_s + i + ": reached the service and failed"_s);
         }
      }

      System::out.println("final state   = "_s + describe(breaker));
      System::out.println("failed calls  = "_s + breaker.getMetrics().getFailedCalls());
      System::out.println("Once open, callers fail fast and the dependency gets"_s);
      System::out.println("a chance to recover instead of more load."_s);
   }

private:
   static String describe(const CircuitBreaker& breaker) {
      switch (breaker.getState()) {
      case CircuitBreakerState::CLOSED:    return("CLOSED (calls pass through)"_s);

      case CircuitBreakerState::OPEN:      return("OPEN (calls rejected at once)"_s);

      case CircuitBreakerState::HALF_OPEN: return("HALF_OPEN (trialling recovery)"_s);

      default:                             return("unknown"_s);
      }
   }
};
} // namespace com::example::resilience

SRISHTI_MAIN(com::example::resilience::CircuitBreakerDemo)
