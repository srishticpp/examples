/*
 * Core Srishti testing examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_TESTING_BASICTESTINGEXAMPLE_HPP
#define COM_EXAMPLE_TESTING_BASICTESTINGEXAMPLE_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/testing/AssertionFailedException.hpp"

namespace com::example::testing {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Demonstrates core assertions, failure diagnostics, and polling.
 * @since SCPP1.0
 *
 * @details The methods are intentionally small so their complete usage is
 * compiled by the linked example tests.
 *
 * @par Usage
 * @code
 * Assertions::assertEquals("Srishti testing"_s, BasicTestingExample::greeting());
 * BasicTestingExample::awaitBackgroundWork();   // returns once the work is observable
 * @endcode
 */
class BasicTestingExample final {
public:

   /**
    * @brief Returns a value suitable for equality assertions.
    * @return The text `"Srishti testing"`.
    *
    * @par Usage
    * @code
    * Assertions::assertEquals(
    *    "Srishti testing"_s, BasicTestingExample::greeting());
    * @endcode
    */
   static String greeting();

   /**
    * @brief Runs a successful asynchronous polling example.
    *
    * @par Usage
    * @code
    * BasicTestingExample::awaitBackgroundWork();
    * // Returns after bounded background work becomes observable.
    * @endcode
    */
   static void awaitBackgroundWork();

   /**
    * @brief Captures an intentional assertion failure as the framework reports it.
    * @return The failure: its message names the comparison, and the operands
    *         travel as values, not as text inside the message.
    *
    * @par Usage
    * @code
    * const AssertionFailedException failure = BasicTestingExample::sampleFailure();
    * failure.getMessage();               // "Values were not equal: sample comparison"
    * failure.getExpected().get<sint>();  // 2
    * failure.getActual().get<sint>();    // 3
    * @endcode
    */
   static com::srishticpp::testing::AssertionFailedException sampleFailure();

private:
   BasicTestingExample() = delete;
};
} // namespace com::example::testing

#endif // COM_EXAMPLE_TESTING_BASICTESTINGEXAMPLE_HPP
