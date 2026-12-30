/*
 * Advanced testingjson example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingjson/JsonTestingExample.hpp"

#include "com/srishticpp/json/JsonParseException.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/cli/TestMain.hpp"
#include "com/srishticpp/testing/json/JsonAssertions.hpp"
#include "com/srishticpp/testing/json/JsonComparisonOptions.hpp"

using namespace com::example::testingjson;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::testing::json;

SRISHTI_TEST(TestingJsonAdvancedExamples, reportsMalformedExpectedJson) {
   Assertions::assertThrows<JsonParseException>(
      Function<void()>([]() {
      JsonAssertions::assertEquals(
         "{\"id\":}"_s,
         JsonTestingExample::responseDocument());
   }));
}

SRISHTI_TEST(TestingJsonAdvancedExamples, reportsMalformedResponseJson) {
   Assertions::assertThrows<JsonParseException>(
      Function<void()>([]() {
      JsonAssertions::assertPathExists("$.id"_s, "{\"id\":"_s);
   }));
}

SRISHTI_TEST(TestingJsonAdvancedExamples, configuresExtraElementBehavior) {
   Assertions::assertThrows<AssertionFailedException>(
      Function<void()>([]() {
      JsonAssertions::assertEquals("[1,2]"_s, "[1,2,3]"_s);
   }));

   JsonAssertions::assertEquals(
      "[1,2]"_s,
      "[2,1]"_s,
      JsonComparisonOptions().withArrayOrderSignificant(false));
}

// The framework supplies the runner entry point: it runs every registered case
// and turns the results into a process exit status a CI job can read.
SRISHTI_TEST_MAIN()
