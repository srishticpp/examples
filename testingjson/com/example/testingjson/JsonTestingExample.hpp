/*
 * Structural JSON testing examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_TESTINGJSON_JSONTESTINGEXAMPLE_HPP
#define COM_EXAMPLE_TESTINGJSON_JSONTESTINGEXAMPLE_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/testing/json/JsonComparisonOptions.hpp"

namespace com::example::testingjson {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::testing::json;
/// @endcond

/**
 * @brief Demonstrates structural documents and constrained JSON paths.
 * @since SCPP1.0
 *
 * @details Parsing and comparison are delegated to `testingjson` and the
 * framework JSON module.
 *
 * @par Usage
 * @code
 * JsonAssertions::assertPathExists(
 *    "$.items[0]"_s, JsonTestingExample::responseDocument());
 * JsonTestingExample::assertResponse();   // completes without failure
 * @endcode
 */
class JsonTestingExample final {
public:

   /**
    * @brief Returns the example response document.
    * @return Strict JSON containing an object and an array.
    *
    * @par Usage
    * @code
    * JsonAssertions::assertPathExists(
    *    "$.items[0]"_s, JsonTestingExample::responseDocument());
    * @endcode
    */
   static String responseDocument();

   /**
    * @brief Verifies the response structure and representative paths.
    *
    * @par Usage
    * @code
    * JsonTestingExample::assertResponse();   // completes without failure
    * @endcode
    */
   static void assertResponse();

   /**
    * @brief Returns options that tolerate unexpected object fields.
    * @return Immutable lenient comparison options.
    *
    * @par Usage
    * @code
    * JsonTestingExample::allowingExtraFields().areExtraFieldsAllowed();
    * // true
    * @endcode
    */
   static JsonComparisonOptions allowingExtraFields();

private:
   JsonTestingExample() = delete;
};
} // namespace com::example::testingjson

#endif // COM_EXAMPLE_TESTINGJSON_JSONTESTINGEXAMPLE_HPP
