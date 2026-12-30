/*
 * Advanced testinghttp example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testinghttp/HttpTestingExample.hpp"

#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/cli/TestMain.hpp"
#include "com/srishticpp/testing/http/HttpAssertions.hpp"

using namespace com::example::testinghttp;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::testing::http;

SRISHTI_TEST(TestingHttpAdvancedExamples, usesAnEphemeralLiveServer) {
   const auto response =
      HttpTestingExample::performLive(HttpTestingExample::request());

   HttpAssertions::assertStatus(201_si, response);
   HttpAssertions::assertBodyContains("\"created\":true"_s, response);
}

SRISHTI_TEST(TestingHttpAdvancedExamples, reportsHttpAssertionFailures) {
   const TestHttpResponse response =
      HttpTestingExample::performInProcess(HttpTestingExample::request());

   const AssertionFailedException failure =
      Assertions::assertThrows<AssertionFailedException>(
         Function<void()>([response]() {
      HttpAssertions::assertStatus(200_si, response);
   }));

   // The operands travel as values, not as text inside the message.
   ASSERT_TRUE(failure.hasExpected());
   ASSERT_EQ(failure.getExpected().get<sint>(), 200_si);
   ASSERT_EQ(failure.getActual().get<sint>(), 201_si);
}

// The framework supplies the runner entry point: it runs every registered case
// and turns the results into a process exit status a CI job can read.
SRISHTI_TEST_MAIN()
