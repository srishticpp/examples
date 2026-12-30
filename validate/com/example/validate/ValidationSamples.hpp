/*
 * Deterministic inputs shared by validation example tests.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_VALIDATE_VALIDATIONSAMPLES_HPP
#define COM_EXAMPLE_VALIDATE_VALIDATIONSAMPLES_HPP

#include "com/srishticpp/lang/String.hpp"

namespace com::example::validate {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Supplies deterministic text used by the validation examples.
 * @since SCPP1.0
 *
 * @details
 * These values keep the example smoke test independent of files, environment
 * variables, DNS, and network services. Applications normally receive
 * equivalent values from their own input boundary.
 *
 * @par Typical usage
 * @code
 *   String email = ValidationSamples::registrationEmail();
 * @endcode
 *
 * @par Thread safety
 * All methods return independent values and are safe to call concurrently.
 */
class ValidationSamples final {
public:

   /** @brief Returns a syntactically valid registration email address.
    * @return `ada@example.org`.
    * @par Usage
    * @code
    * String email = ValidationSamples::registrationEmail();
    * @endcode
    */
   static String registrationEmail() {
      return("ada@example.org"_s);
   }

   /** @brief Returns a syntactically valid HTTPS documentation URL.
    * @return `https://example.org/docs`.
    * @par Usage
    * @code
    * String url = ValidationSamples::documentationUrl();
    * @endcode
    */
   static String documentationUrl() {
      return("https://example.org/docs"_s);
   }

   /** @brief Returns a traversal-free relative asset path.
    * @return `assets/images/logo.png`.
    * @par Usage
    * @code
    * String path = ValidationSamples::safeRelativePath();
    * @endcode
    */
   static String safeRelativePath() {
      return("assets/images/logo.png"_s);
   }

   /** @brief Returns a strict JSON object.
    * @return A JSON object containing an enabled flag.
    * @par Usage
    * @code
    * String json = ValidationSamples::settingsJson();
    * @endcode
    */
   static String settingsJson() {
      return("{\"enabled\":true}"_s);
   }

private:
   /// @cond INTERNAL
   // Static utility class.
   ValidationSamples() = delete;
   /// @endcond
};
} // namespace com::example::validate

#endif // COM_EXAMPLE_VALIDATE_VALIDATIONSAMPLES_HPP
