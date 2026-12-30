/*
 * Basic testingcli example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingcli/CliTestingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"

using namespace com::example::testingcli;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;

SRISHTI_TAGGED_TEST(CliExampleTargetSuite, selectedPasses, "cli-example"_s) {
   ASSERT_TRUE(true);
}

SRISHTI_TEST(TestingCliExamples, displaysCommandLineConfiguration) {
   const String usage = CliTestingExample::usage();

   ASSERT_NE(usage.indexOf("--list"_s), -1_si);
   ASSERT_NE(usage.indexOf("--filter SUITE.TEST"_s), -1_si);
   ASSERT_NE(usage.indexOf("--include-tag TAG"_s), -1_si);
   ASSERT_NE(usage.indexOf("--report console|junit|json"_s), -1_si);
}

SRISHTI_TEST(TestingCliExamples, listsAndDiscoversSelectedTests) {
   StandardOutputCapture capture;
   const sint            exitCode = CliTestingExample::run(
      Array<String>::of(
         "--list"_s,
         "--suite"_s,
         "CliExampleTargetSuite"_s));

   ASSERT_EQ(0_si, exitCode);
   ASSERT_NE(capture.getOutput().indexOf("CliExampleTargetSuite.selectedPasses"_s), -1_si);
}

SRISHTI_TEST(TestingCliExamples, filtersByTag) {
   StandardOutputCapture capture;
   const sint            exitCode = CliTestingExample::run(
      Array<String>::of(
         "--list"_s,
         "--include-tag"_s,
         "cli-example"_s));

   ASSERT_EQ(0_si, exitCode);
   ASSERT_NE(capture.getOutput().indexOf("CliExampleTargetSuite.selectedPasses"_s), -1_si);
}
