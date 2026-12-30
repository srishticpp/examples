/*
 * Srishti linked-test command-line examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_TESTINGCLI_CLITESTINGEXAMPLE_HPP
#define COM_EXAMPLE_TESTINGCLI_CLITESTINGEXAMPLE_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::testingcli {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Exposes the standard linked-test CLI for compiled examples.
 * @since SCPP1.0
 *
 * @details This facade delegates to `TestCommandLineRunner`; it does not
 * implement another discovery, filtering, or reporting path.
 *
 * @par Usage
 * @code
 * CliTestingExample::usage().contains("--list"_s);   // true
 * CliTestingExample::run(
 *    Array<String>::of("--list"_s, "--suite"_s, "UserTests"_s));   // 0
 * @endcode
 */
class CliTestingExample final {
public:

   /**
    * @brief Returns the standard CLI help text.
    * @return Stable usage text from the framework runner.
    *
    * @par Usage
    * @code
    * CliTestingExample::usage().contains("--list"_s);   // true
    * @endcode
    */
   static String usage();

   /**
    * @brief Parses and runs linked tests using standard CLI semantics.
    * @param arguments Tokens after the executable name.
    * @return Zero for success, one for a test failure, or two for bad input.
    *
    * @par Usage
    * @code
    * const sint exitCode = CliTestingExample::run(
    *    Array<String>::of("--list"_s, "--suite"_s, "UserTests"_s));
    * exitCode;   // 0
    * @endcode
    */
   static sint run(const Array<String>& arguments);

private:
   CliTestingExample() = delete;
};
} // namespace com::example::testingcli

#endif // COM_EXAMPLE_TESTINGCLI_CLITESTINGEXAMPLE_HPP
