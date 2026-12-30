/*
 * Bearer-token authentication that compares an HMAC of the token in constant time.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DIGESTBEARERAUTHENTICATIONPROVIDER_HPP
#define COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DIGESTBEARERAUTHENTICATIONPROVIDER_HPP

#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationProvider.hpp"
#include "com/srishticpp/auth/Credentials.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/SecretString.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::auth::postgresdeployment {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::auth::Authentication;
using com::srishticpp::auth::AuthenticationProvider;
using com::srishticpp::auth::Credentials;
/// @endcond

/**
 * @brief Accepts exactly one externally issued bearer token and answers with an
 * identity that was verified earlier (here, by password).
 *
 * It keeps no copy of the token: only an HMAC-SHA256 tag of it under a random
 * per-process key, and a presented token is checked by recomputing the tag and
 * comparing in constant time through Mac::verify. A real deployment would ask
 * the issuer (or verify a signed token) instead. Copies share one key and tag.
 */
class DigestBearerAuthenticationProvider final : public DefaultObject, public AuthenticationProvider {
public:

   /**
    * @brief Creates a provider for one token.
    *
    * @param externallyIssuedToken the token the issuer handed out
    * @param verifiedIdentity the identity a matching token stands for
    */
   DigestBearerAuthenticationProvider(const SecretString& externallyIssuedToken, Authentication verifiedIdentity);

   /// @brief Returns whether the credentials are a bearer token.
   sbool supports(const Credentials& credentials) const noexcept override;

   /**
    * @brief Authenticates a bearer token.
    *
    * @param credentials the bearer-token credentials
    * @return the verified identity, marked as authenticated by bearer token
    * @throws BadCredentialsException when the token does not match
    */
   Authentication authenticate(const Credentials& credentials) const override;

   /// @brief Returns "external-bearer".
   String name() const override;

   /// @brief Returns whether this provider has no state.
   sbool isNull() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::auth::postgresdeployment

#endif // COM_EXAMPLE_AUTH_POSTGRESDEPLOYMENT_DIGESTBEARERAUTHENTICATIONPROVIDER_HPP
