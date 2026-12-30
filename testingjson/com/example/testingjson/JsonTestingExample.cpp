/*
 * Structural JSON testing example implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testingjson/JsonTestingExample.hpp"

#include "com/srishticpp/testing/json/JsonAssertions.hpp"

namespace com::example::testingjson {

String JsonTestingExample::responseDocument() {
   return(
      "{\"user\":{\"id\":42,\"name\":\"Ada\"},"
      "\"items\":[{\"sku\":\"A1\"},{\"sku\":\"B2\"}],"
      "\"metadata\":{\"generated\":true}}"_s);
}

void JsonTestingExample::assertResponse() {
   const String actual = responseDocument();

   JsonAssertions::assertEquals(
      "{\"items\":[{\"sku\":\"A1\"},{\"sku\":\"B2\"}],"
      "\"metadata\":{\"generated\":true},"
      "\"user\":{\"name\":\"Ada\",\"id\":42.0}}"_s,
      actual);
   JsonAssertions::assertPathEquals("$.user.id"_s, "42"_s, actual);
   JsonAssertions::assertPathExists("$.items[1].sku"_s, actual);
   JsonAssertions::assertPathMissing("$.user.password"_s, actual);
}

JsonComparisonOptions JsonTestingExample::allowingExtraFields() {
   return(JsonComparisonOptions().withExtraFieldsAllowed(true));
}
} // namespace com::example::testingjson
