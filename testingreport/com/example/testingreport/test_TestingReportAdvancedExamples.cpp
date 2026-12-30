/*
 * Advanced testingreport example coverage and test entry point.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingreport/ReportingExample.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/cli/TestMain.hpp"
#include "com/srishticpp/testing/json/JsonAssertions.hpp"

using namespace com::example::testingreport;
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::testing::json;

SRISHTI_TEST(TestingReportAdvancedExamples, preservesAbortedAndTimedOutStatuses) {
   const Array<TestResult> results = ReportingExample::results();

   ASSERT_EQ(TestStatus::ABORTED, results[4_si].getStatus());
   ASSERT_EQ(TestStatus::TIMED_OUT, results[5_si].getStatus());
   ASSERT_NE(ReportingExample::consoleReport().indexOf("[ABORTED] ReportingExample.aborts"_s), -1_si);
   ASSERT_NE(ReportingExample::consoleReport().indexOf("[TIMED_OUT] ReportingExample.timesOut"_s), -1_si);
}

SRISHTI_TEST(TestingReportAdvancedExamples, writesReportsToATemporaryDirectory) {
   TemporaryDirectory directory("srishti-testing-example-"_s);
   const Array<File>  files =
      ReportingExample::writeReports(directory.getPath());

   ASSERT_EQ(3_si, files.length());
   ASSERT_TRUE(Files::exists(files[0_si]));
   ASSERT_TRUE(Files::exists(files[1_si]));
   ASSERT_TRUE(Files::exists(files[2_si]));
   ASSERT_NE(Files::readString(files[0_si]).indexOf(u8"\u2502 Total"_s), -1_si);
   JsonAssertions::assertPathEquals(
      "$.summary.timedOut"_s,
      "1"_s,
      Files::readString(files[2_si]));
}

SRISHTI_TEST_MAIN()
