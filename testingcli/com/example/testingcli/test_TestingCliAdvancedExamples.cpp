/*
 * Advanced testingcli example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingcli/CliTestingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/cli/TestMain.hpp"

using namespace com::example::testingcli;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;

namespace {
sbool cliFailureEnabled = false;
}

SRISHTI_TEST(CliExampleSelectedSuite, firstPasses) {
   ASSERT_TRUE(true);
}

SRISHTI_TEST(CliExampleSelectedSuite, secondPasses) {
   ASSERT_TRUE(true);
}

SRISHTI_TEST(CliExampleFailureSuite, conditionallyFails) {
   if (cliFailureEnabled) {
      Assertions::fail("intentional CLI exit-code example"_s);
   }
}

SRISHTI_TEST(TestingCliAdvancedExamples, runsOneSelectedTest) {
   StandardOutputCapture capture;
   const sint            exitCode = CliTestingExample::run(
      Array<String>::of(
         "--filter"_s,
         "CliExampleSelectedSuite.firstPasses"_s));

   ASSERT_EQ(0_si, exitCode);
   ASSERT_NE(capture.getOutput().indexOf(u8"\u2502 Passed"_s), -1_si);
}

SRISHTI_TEST(TestingCliAdvancedExamples, distinguishesTestAndUsageExitCodes) {
   {
      StandardOutputCapture capture;

      cliFailureEnabled = true;
      const sint failureExitCode = CliTestingExample::run(
         Array<String>::of("--suite"_s, "CliExampleFailureSuite"_s));
      cliFailureEnabled = false;

      ASSERT_EQ(1_si, failureExitCode);
      // The console headline: "FAIL -- 1 failed, N passed".
      ASSERT_NE(capture.getOutput().indexOf("1 failed"_s), -1_si);
   }
   {
      StandardErrorCapture capture;
      const sint           usageExitCode = CliTestingExample::run(
         Array<String>::of("--jobs"_s, "2"_s));

      ASSERT_EQ(2_si, usageExitCode);
      ASSERT_NE(capture.getOutput().indexOf("Unsupported test parallelism"_s),
                -1_si);
   }
}

SRISHTI_TEST(TestingCliAdvancedExamples, combinesSuiteAndTestFilters) {
   StandardOutputCapture capture;
   const sint            exitCode = CliTestingExample::run(
      Array<String>::of(
         "--list"_s,
         "--suite"_s,
         "CliExampleSelectedSuite"_s,
         "--test"_s,
         "second*"_s));

   ASSERT_EQ(0_si, exitCode);
   ASSERT_NE(capture.getOutput().indexOf("secondPasses"_s), -1_si);
   ASSERT_FALSE(capture.getOutput().contains("firstPasses"_s));
}

// The framework supplies the runner entry point: it runs every registered case
// and turns the results into a process exit status a CI job can read.
SRISHTI_TEST_MAIN()
