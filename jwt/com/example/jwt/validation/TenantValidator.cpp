/*
 * Custom JWT claim validator requiring the example tenant.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/* The tenant rule CustomClaimValidatorDemo adds to its JwtValidator. */
#include "com/example/jwt/validation/TenantValidator.hpp"

#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/jwt/JwtValidationErrorCode.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;

namespace com::example::jwt::validation {

Optional<JwtValidationError> TenantValidator::validate(const JwtClaims& claims,
                                                       sunused const JwtClaimValidationContext& context) const {
   const Optional<JsonElement> tenant = claims.claim("tenant"_s);

   if (!tenant.isPresent() || !tenant.get().isString() ||
       tenant.get().asString() != "example-tenant"_s) {
      return(Optional<JwtValidationError>::of(JwtValidationError(
                                                 JwtValidationErrorCode::CUSTOM_VALIDATION_FAILED,
                                                 "tenant"_s,
                                                 "tenant claim is not permitted"_s)));
   }
   return(Optional<JwtValidationError>::empty());
}
} // namespace com::example::jwt::validation
