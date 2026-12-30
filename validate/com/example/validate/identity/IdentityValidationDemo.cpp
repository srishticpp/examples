// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Validate: check identity and URL syntax without external I/O.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/validate/EmailValidator.hpp"
#include "com/srishticpp/validate/UrlValidator.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::validate;

namespace com::example::validate::identity {

/**
 * @brief Checks email address and URL syntax without any network access.
 */
class IdentityValidationDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String email = "ada@example.org"_s;
      const String url   = "https://example.org/docs"_s;

      if (EmailValidator::isValid(email)) {
         System::out.println("Valid email syntax: "_s + email);
      }
      if (UrlValidator::isValid(url)) {
         System::out.println("Valid URL syntax: "_s + url);
      }
   }
};
} // namespace com::example::validate::identity

SRISHTI_MAIN(com::example::validate::identity::IdentityValidationDemo)
