/*
 * Console, XML, and JSON test-report example implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingreport/ReportingExample.hpp"

#include "com/srishticpp/io/Files.hpp"
#include "com/srishticpp/testing/TestDescriptor.hpp"
#include "com/srishticpp/testing/TestFailure.hpp"
#include "com/srishticpp/testing/TestStatus.hpp"
#include "com/srishticpp/testing/report/ConsoleTestReporter.hpp"
#include "com/srishticpp/testing/report/JUnitXmlTestReporter.hpp"
#include "com/srishticpp/testing/report/JsonTestReporter.hpp"
#include "com/srishticpp/time/Duration.hpp"

namespace com::example::testingreport {
using namespace com::srishticpp::testing::report;
using namespace com::srishticpp::time;

Array<TestResult> ReportingExample::results() {
   return(Array<TestResult>::of(
             TestResult(
                descriptor("passes"_s, 1_si),
                TestStatus::PASSED,
                Array<TestFailure>(),
                Duration::ofMillis(1_sl),
                String::EMPTY),
             TestResult(
                descriptor("fails"_s, 2_si),
                TestStatus::FAILED,
                Array<TestFailure>::of(
                   TestFailure(
                      "AssertionFailedException"_s,
                      "expected true"_s,
                      "ReportingExample.cpp"_s,
                      2_si)),
                Duration::ofMillis(2_sl),
                String::EMPTY),
             TestResult(
                descriptor("skips"_s, 3_si),
                TestStatus::SKIPPED,
                Array<TestFailure>(),
                Duration(),
                "service unavailable"_s),
             TestResult(
                descriptor("disabled"_s, 4_si),
                TestStatus::DISABLED,
                Array<TestFailure>(),
                Duration(),
                "disabled by registration"_s),
             TestResult(
                descriptor("aborts"_s, 5_si),
                TestStatus::ABORTED,
                Array<TestFailure>(),
                Duration(),
                "cancelled"_s),
             TestResult(
                descriptor("timesOut"_s, 6_si),
                TestStatus::TIMED_OUT,
                Array<TestFailure>(),
                Duration::ofMillis(10_sl),
                "deadline exceeded"_s)));
}

String ReportingExample::consoleReport() {
   return(ConsoleTestReporter::render(results()));
}

String ReportingExample::junitReport() {
   return(JUnitXmlTestReporter::render(results(), "Testing example"_s));
}

String ReportingExample::jsonReport() {
   return(JsonTestReporter::render(results(), "Testing example"_s));
}

Array<File> ReportingExample::writeReports(const File& directory) {
   Files::createDirectories(directory);

   const File consoleFile(directory, "testing-report.txt"_s);
   const File junitFile(directory, "testing-report.xml"_s);
   const File jsonFile(directory, "testing-report.json"_s);

   Files::writeString(consoleFile, consoleReport());
   Files::writeString(junitFile, junitReport());
   Files::writeString(jsonFile, jsonReport());

   return(Array<File>::of(consoleFile, junitFile, jsonFile));
}

TestDescriptor ReportingExample::descriptor(const String& name, sint line) {
   return(TestDescriptor(
             "ReportingExample"_s,
             name,
             Array<String>(),
             false,
             "ReportingExample.cpp"_s,
             line));
}
} // namespace com::example::testingreport
