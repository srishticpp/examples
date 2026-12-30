/*
 * Custom JWT claim validator requiring the example tenant.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/* An application-defined claim rule plugged into JwtValidator by CustomClaimValidatorDemo. */
#pragma once
#ifndef COM_EXAMPLE_JWT_VALIDATION_TENANTVALIDATOR_HPP
#define COM_EXAMPLE_JWT_VALIDATION_TENANTVALIDATOR_HPP

#include "com/srishticpp/jwt/JwtClaimValidationContext.hpp"
#include "com/srishticpp/jwt/JwtClaimValidator.hpp"
#include "com/srishticpp/jwt/JwtClaims.hpp"
#include "com/srishticpp/jwt/JwtValidationError.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Optional.hpp"

namespace com::example::jwt::validation {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using ::com::srishticpp::jwt::JwtClaimValidationContext;
using ::com::srishticpp::jwt::JwtClaimValidator;
using ::com::srishticpp::jwt::JwtClaims;
using ::com::srishticpp::jwt::JwtValidationError;
/// @endcond

/**
 * @brief A claim validator that accepts a token only for the tenant "example-tenant".
 *
 * Shows how an application adds its own rule beside the registered-claim checks:
 * the validator reads the custom "tenant" claim and reports a
 * CUSTOM_VALIDATION_FAILED error when it is absent, not a string, or another
 * tenant. It holds no state and is safe to share between threads.
 *
 * @par Usage
 * @code
 * const JwtValidator validator = JwtValidator::builder()
 *                                .customValidator(SafePointer<TenantValidator>::create())
 *                                .build();
 * @endcode
 *
 * @since SCPP1.0
 */
class TenantValidator final : public DefaultObject, public JwtClaimValidator {
public:

   /**
    * @brief Checks that the "tenant" claim is the string "example-tenant".
    *
    * @param claims the claims of the token being validated
    * @param context the validation context (unused by this rule)
    * @return an empty Optional when the tenant is permitted; otherwise the error
    *
    * @par Usage
    * @code
    * TenantValidator().validate(claims, context).isPresent();   // false for "example-tenant"
    * @endcode
    */
   Optional<JwtValidationError> validate(const JwtClaims& claims,
                                         const JwtClaimValidationContext& context) const override;
};
} // namespace com::example::jwt::validation
#endif  // COM_EXAMPLE_JWT_VALIDATION_TENANTVALIDATOR_HPP
