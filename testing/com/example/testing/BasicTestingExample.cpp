/*
 * Core Srishti testing example implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testing/BasicTestingExample.hpp"

#include "com/srishticpp/lang/Atomic.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/time/Duration.hpp"

namespace com::example::testing {
using namespace com::srishticpp::testing;
using namespace com::srishticpp::time;

String BasicTestingExample::greeting() {
   return("Srishti "_s + "testing"_s);
}

void BasicTestingExample::awaitBackgroundWork() {
   Atomic<sbool>       ready(false);
   SafePointer<Thread> producer = Thread::of([ready]() mutable {
         Thread::sleep(10_sl);
         ready.set(true);
      }, "TestingExampleProducer"_s);

   producer->start();
   Await::until(
      Function<sbool()>([ready]() mutable {
         return(ready.get());
      }),
      Duration::ofSeconds(1_sl));
   producer->join();

   Eventually::assertThat(
      Function<void()>([ready]() mutable {
         ASSERT_TRUE(ready.get());
      }),
      Duration::ofSeconds(1_sl));
}

AssertionFailedException BasicTestingExample::sampleFailure() {
   try {
      Assertions::assertEquals(
         2_si,
         3_si,
         "sample comparison"_s);
   } catch (const AssertionFailedException& failure) {
      return(failure);
   }
   return(AssertionFailedException("the sample comparison did not fail"_s));
}
} // namespace com::example::testing
