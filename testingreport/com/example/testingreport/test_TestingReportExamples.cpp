/*
 * Basic testingreport example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingreport/ReportingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/json/JsonAssertions.hpp"

using namespace com::example::testingreport;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::testing::json;

SRISHTI_TEST(TestingReportExamples, rendersConsoleSummaryAndFailures) {
   const String report = ReportingExample::consoleReport();

   ASSERT_NE(report.indexOf("Srishti test report: 6 tests"_s), -1_si);
   ASSERT_NE(report.indexOf("[FAILED] ReportingExample.fails"_s), -1_si);
   ASSERT_NE(report.indexOf("[SKIPPED] ReportingExample.skips"_s), -1_si);
   ASSERT_NE(report.indexOf(u8"\u2502 Passed"_s), -1_si);
   // The headline names each nonzero status: "FAIL -- 1 failed, ...".
   ASSERT_NE(report.indexOf("1 failed"_s), -1_si);
}

SRISHTI_TEST(TestingReportExamples, rendersJUnitXml) {
   const String report = ReportingExample::junitReport();

   ASSERT_NE(report.indexOf("<testsuites"_s), -1_si);
   ASSERT_NE(report.indexOf("Testing example"_s), -1_si);
   ASSERT_NE(report.indexOf("<failure"_s), -1_si);
   ASSERT_NE(report.indexOf("<skipped"_s), -1_si);
}

SRISHTI_TEST(TestingReportExamples, rendersJsonCheckedByTestingJson) {
   const String report = ReportingExample::jsonReport();

   JsonAssertions::assertPathEquals("$.summary.tests"_s, "6"_s, report);
   JsonAssertions::assertPathEquals("$.summary.failed"_s, "1"_s, report);
   JsonAssertions::assertPathEquals("$.summary.skipped"_s, "1"_s, report);
}
