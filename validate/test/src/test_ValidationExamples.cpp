// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Executable smoke test for the installed-SDK validation examples.
#include "com/example/validate/ValidationSamples.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/validate/EmailValidator.hpp"
#include "com/srishticpp/validate/JsonValidator.hpp"
#include "com/srishticpp/validate/PathValidator.hpp"
#include "com/srishticpp/validate/UrlValidator.hpp"

using com::example::validate::ValidationSamples;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::validate;

class ValidationExamplesTest {
public:
   static void main(sunused const Array<String>& args) {
      require(EmailValidator::isValid(
                 ValidationSamples::registrationEmail()),
              "registration email must be valid"_s);
      require(UrlValidator::isValid(
                 ValidationSamples::documentationUrl()),
              "documentation URL must be valid"_s);
      require(PathValidator::isSafePath(
                 ValidationSamples::safeRelativePath()),
              "sample path must be traversal-free"_s);
      require(JsonValidator::isValidJsonObject(
                 ValidationSamples::settingsJson()),
              "settings sample must be a JSON object"_s);
      require(!EmailValidator::isValid("not-an-address"_s),
              "malformed email must be rejected"_s);
      require(!PathValidator::isSafePath("../secret.txt"_s),
              "parent traversal must be rejected"_s);
   }

private:
   static void require(sbool condition, const String& message) {
      if (!condition) {
         throw IllegalStateException(message);
      }
   }
};

SRISHTI_MAIN(ValidationExamplesTest)
