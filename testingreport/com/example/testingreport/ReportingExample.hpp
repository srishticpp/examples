/*
 * Console, XML, and JSON test-report examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_TESTINGREPORT_REPORTINGEXAMPLE_HPP
#define COM_EXAMPLE_TESTINGREPORT_REPORTINGEXAMPLE_HPP

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/testing/TestDescriptor.hpp"
#include "com/srishticpp/testing/TestResult.hpp"

namespace com::example::testingreport {
/// @cond INTERNAL
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
/// @endcond

/**
 * @brief Builds representative test results and renders every report format.
 * @since SCPP1.0
 *
 * @details The sample contains one result for each terminal `TestStatus`. The
 * reporters remain the production implementations from `testingreport`.
 *
 * @par Usage
 * @code
 * ReportingExample::results().length();                        // 6
 * ReportingExample::junitReport().contains("<testsuites"_s);   // true
 * @endcode
 */
class ReportingExample final {
public:

   /**
    * @brief Returns results covering every terminal status.
    * @return Six detached representative results.
    *
    * @par Usage
    * @code
    * ReportingExample::results().length();   // 6
    * @endcode
    */
   static Array<TestResult> results();

   /**
    * @brief Renders a human-readable report.
    * @return Complete console report.
    *
    * @par Usage
    * @code
    * ReportingExample::consoleReport().contains(u8"\u2502 Total"_s);  // true
    * @endcode
    */
   static String consoleReport();

   /**
    * @brief Renders a JUnit-compatible XML report.
    * @return Well-formed JUnit XML text.
    *
    * @par Usage
    * @code
    * ReportingExample::junitReport().contains("<testsuites"_s);   // true
    * @endcode
    */
   static String junitReport();

   /**
    * @brief Renders a machine-readable JSON report.
    * @return Strict JSON report text.
    *
    * @par Usage
    * @code
    * JsonAssertions::assertPathEquals(
    *    "$.summary.tests"_s, "6"_s, ReportingExample::jsonReport());
    * @endcode
    */
   static String jsonReport();

   /**
    * @brief Writes all report formats beneath a caller-owned directory.
    * @param directory Existing output directory.
    * @return The three report files in console, XML, JSON order.
    *
    * @par Usage
    * @code
    * TemporaryDirectory directory("reports-"_s);
    * const Array<File> files =
    *    ReportingExample::writeReports(directory.getPath());
    * files.length();   // 3
    * @endcode
    */
   static Array<File> writeReports(const File& directory);

private:
   ReportingExample() = delete;

   /// Describes one sample test of the fixed suite, named for its outcome.
   static TestDescriptor descriptor(const String& name, sint line);
};
} // namespace com::example::testingreport

#endif // COM_EXAMPLE_TESTINGREPORT_REPORTINGEXAMPLE_HPP
