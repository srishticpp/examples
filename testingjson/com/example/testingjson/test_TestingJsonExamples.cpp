/*
 * Basic testingjson example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingjson/JsonTestingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/json/JsonAssertions.hpp"

using namespace com::example::testingjson;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::testing::json;

SRISHTI_TEST(TestingJsonExamples, checksObjectsArraysAndPaths) {
   JsonTestingExample::assertResponse();

   JsonAssertions::assertPathEquals(
      "$.items[0]"_s,
      "{\"sku\":\"A1\"}"_s,
      JsonTestingExample::responseDocument());
}

SRISHTI_TEST(TestingJsonExamples, optionallyAllowsExtraObjectFields) {
   ASSERT_TRUE(JsonTestingExample::allowingExtraFields().areExtraFieldsAllowed());
   JsonAssertions::assertEquals(
      "{\"user\":{\"id\":42}}"_s,
      JsonTestingExample::responseDocument(),
      JsonTestingExample::allowingExtraFields());
}

SRISHTI_TEST(TestingJsonExamples, rejectsExtraFieldsByDefault) {
   Assertions::assertThrows<AssertionFailedException>(
      Function<void()>([]() {
      JsonAssertions::assertEquals(
         "{\"id\":42}"_s,
         "{\"id\":42,\"extra\":true}"_s);
   }));
}
