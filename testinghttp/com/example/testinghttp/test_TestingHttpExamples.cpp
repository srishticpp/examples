/*
 * Basic testinghttp example coverage.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testinghttp/HttpTestingExample.hpp"

#include "com/srishticpp/http/HttpMethod.hpp"
#include "com/srishticpp/testing/SrishtiTest.hpp"
#include "com/srishticpp/testing/http/HttpAssertions.hpp"

using namespace com::example::testinghttp;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing;
using namespace com::srishticpp::testing::http;
using com::srishticpp::http::HttpMethod;

SRISHTI_TEST(TestingHttpExamples, buildsACompleteRequest) {
   const TestHttpRequest request = HttpTestingExample::request();

   ASSERT_TRUE(request.getMethod().equals(HttpMethod::POST()));
   ASSERT_EQ("/items?view=full+view"_s, request.getTarget());
   ASSERT_EQ("application/json"_s, request.getHeaders().get("Accept"_s));
   ASSERT_EQ(2_si, request.getHeaders().values("X-Trace"_s).length());
   ASSERT_EQ("session=example"_s, request.getHeaders().get("Cookie"_s));
   ASSERT_TRUE(request.hasBody());
}

SRISHTI_TEST(TestingHttpExamples, usesTheInProcessProductionPipeline) {
   const TestHttpResponse response =
      HttpTestingExample::performInProcess(HttpTestingExample::request());

   HttpAssertions::assertStatus(201_si, response);
   HttpAssertions::assertHeader("X-Example"_s, "testing"_s, response);
   HttpAssertions::assertCookie("session"_s, "example"_s, response);
   HttpAssertions::assertJsonBody(
      "{\"items\":[1,2],\"created\":true}"_s,
      response);
}
