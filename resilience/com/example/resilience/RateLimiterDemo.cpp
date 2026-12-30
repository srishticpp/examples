// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti resilience: cap how often something may happen.
//
// A rate limiter protects the thing you are calling, and sometimes yourself:
// a paid API with a quota, a database that degrades under burst, a login
// endpoint you do not want brute-forced.
//
// This is a FIXED WINDOW limiter: limitForPeriod permits are issued every
// refreshPeriod. timeoutDuration decides what happens when the permits are
// gone -- zero means "fail immediately", a positive value means "wait up to
// this long for the window to refresh".
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/resilience/ratelimiter/RateLimitExceededException.hpp"
#include "com/srishticpp/resilience/ratelimiter/RateLimiter.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::resilience::ratelimiter;
using namespace com::srishticpp::time;

namespace com::example::resilience {

class RateLimiterDemo {
public:
   static void main(sunused const Array<String>& args) {
      RateLimiter limiter = RateLimiter::builder("inventory"_s)
                            .limitForPeriod(3_si)
                            .refreshPeriod(Duration::ofSeconds(1_sl))
                            // Zero timeout: over the limit fails at once rather
                            // than parking the caller's thread.
                            .timeoutDuration(Duration())
                            .build();

      for (sint i = 1_si; i <= 5_si; ++i) {
         try {
            const Integer value = limiter.execute<Integer>(
               Function<Integer()>([i] {
                  return(Integer(i));
               }));
            System::out.formatln("call {}: allowed  -> {}"_s, i, value);
         } catch (const RateLimitExceededException&) {
            System::out.println("call "_s + i + ": REJECTED (permits exhausted)"_s);
         }
      }

      System::out.println("3 permits per second, so calls 4 and 5 are rejected"_s);
      System::out.println("until the window refreshes."_s);
   }
};
} // namespace com::example::resilience

SRISHTI_MAIN(com::example::resilience::RateLimiterDemo)
