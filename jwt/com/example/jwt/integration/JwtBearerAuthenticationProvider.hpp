/*
 * Adapter that authenticates bearer credentials by verifying their JWT.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/* JWT-to-auth adapter used by the auth and HTTP bearer examples. */
#pragma once
#ifndef COM_EXAMPLE_JWT_INTEGRATION_JWTBEARERAUTHENTICATIONPROVIDER_HPP
#define COM_EXAMPLE_JWT_INTEGRATION_JWTBEARERAUTHENTICATIONPROVIDER_HPP

#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationProvider.hpp"
#include "com/srishticpp/auth/CredentialType.hpp"
#include "com/srishticpp/auth/Credentials.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumer.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::jwt::integration {
/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using ::com::srishticpp::auth::Authentication;
using ::com::srishticpp::auth::AuthenticationProvider;
using ::com::srishticpp::auth::CredentialType;
using ::com::srishticpp::auth::Credentials;
using ::com::srishticpp::jwt::JwtTokenConsumer;
/// @endcond

/**
 * @brief Adapts a JwtTokenConsumer into an AuthenticationProvider for bearer tokens.
 *
 * A bearer credential is authenticated by consuming its compact JWT; the
 * verified token's subject becomes the principal's id and name, with no roles
 * or permissions. Every failure -- a credential of another type, a token the
 * consumer rejects, or a token without a subject -- surfaces as the same
 * BadCredentialsException, so a caller learns nothing about why a token was
 * refused. The provider holds only its consumer and is safe to share between
 * threads when the consumer is.
 *
 * @par Usage
 * @code
 * const JwtSecretKey key = ExampleSupport::hmacKey("JWT_EXAMPLE_HMAC_KEY"_s);
 * const SafePointer<JwtBearerAuthenticationProvider> provider =
 *    SafePointer<JwtBearerAuthenticationProvider>::create(ExampleSupport::hmacConsumer(key));
 * const String compact = ExampleSupport::hmacIssuer(key, "auth-adapter-key"_s)
 *                        .issue(ExampleSupport::exampleClaims());
 * provider->authenticate(BearerTokenCredentials(SecretString::of(compact)))
 *    .principal().id();   // "example-user"
 * @endcode
 *
 * @since SCPP1.0
 */
class JwtBearerAuthenticationProvider final :
   public DefaultObject,
   public AuthenticationProvider {
public:

   /**
    * @brief Creates a provider that verifies bearer tokens with a consumer.
    *
    * @param consumer the consumer that verifies and validates each token
    *
    * @par Usage
    * @code
    * const SafePointer<JwtBearerAuthenticationProvider> provider =
    *    SafePointer<JwtBearerAuthenticationProvider>::create(ExampleSupport::hmacConsumer(key));
    * @endcode
    */
   explicit JwtBearerAuthenticationProvider(JwtTokenConsumer consumer);

   /**
    * @brief Releases this handle; the consumer goes with the last handle.
    */
   ~JwtBearerAuthenticationProvider() override;

   /**
    * @brief Reports whether a credential is a bearer token.
    *
    * @param credentials the credential to inspect
    * @return true for a BEARER_TOKEN credential
    *
    * @par Usage
    * @code
    * provider->supports(BearerTokenCredentials(SecretString::of(compact)));   // true
    * @endcode
    */
   sbool supports(const Credentials& credentials) const noexcept override;

   /**
    * @brief Authenticates a bearer credential by verifying its JWT.
    *
    * @param credentials the bearer credential carrying the compact token
    * @return an authenticated result whose principal is the token's subject
    * @throws BadCredentialsException if the credential is not a bearer token, the
    *         token is rejected, or it carries no subject
    *
    * @par Usage
    * @code
    * provider->authenticate(BearerTokenCredentials(SecretString::of(compact)))
    *    .principal().id();   // "example-user"
    * provider->authenticate(BearerTokenCredentials(SecretString::of("not-a-jwt"_s)));
    * // throws BadCredentialsException
    * @endcode
    */
   Authentication authenticate(const Credentials& credentials) const override;

   /**
    * @brief Returns the provider name.
    *
    * @return "jwt-bearer-example"
    */
   String name() const override;

   /**
    * @brief Returns the credential types this provider accepts.
    *
    * @return an array holding only BEARER_TOKEN
    */
   Array<CredentialType> supportedCredentialTypes() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::jwt::integration
#endif  // COM_EXAMPLE_JWT_INTEGRATION_JWTBEARERAUTHENTICATIONPROVIDER_HPP
