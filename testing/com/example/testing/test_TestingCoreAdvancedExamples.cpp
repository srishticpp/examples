/*
 * Advanced testing-module example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testing/BasicTestingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/cli/TestMain.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::example::testing;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::time;

SRISHTI_PARAMETERIZED_TEST(
   TestingCoreAdvancedExamples,
   demonstratesParameterizedRegistration,
   ArgumentsSource::inlineValues(1_si, 2_si, 3_si)) {
   ASSERT_GT(arguments.get<sint>(0_si), 0_si);
}

SRISHTI_TAGGED_TEST(
   TestingCoreAdvancedExamples,
   demonstratesTags,
   "example"_s,
   "fast"_s) {
   ASSERT_EQ("Srishti testing"_s, BasicTestingExample::greeting());
}

SRISHTI_TIMED_TEST(
   TestingCoreAdvancedExamples,
   demonstratesPollingInsideADeadline,
   Duration::ofSeconds(2_sl)) {
   BasicTestingExample::awaitBackgroundWork();
}

SRISHTI_TEST(TestingCoreAdvancedExamples, demonstratesFailureReporting) {
   const AssertionFailedException failure = BasicTestingExample::sampleFailure();

   // The message names the comparison; the operands are carried as values, which
   // is what lets a reporter render "expected: 2, actual: 3" without parsing text.
   ASSERT_NE(failure.getMessage().indexOf("sample comparison"_s), -1_si);
   ASSERT_TRUE(failure.hasExpected());
   ASSERT_EQ(failure.getExpected().get<sint>(), 2_si);
   ASSERT_EQ(failure.getActual().get<sint>(), 3_si);
}

// The framework supplies the runner entry point: it runs every registered case
// and turns the results into a process exit status a CI job can read.
SRISHTI_TEST_MAIN()
