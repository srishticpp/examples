/*
 * Adapter that authenticates bearer credentials by verifying their JWT.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/* Verifies a bearer credential's compact JWT and turns its subject into a principal. */
#include "com/example/jwt/integration/JwtBearerAuthenticationProvider.hpp"

#include "com/srishticpp/auth/AuthenticationMethod.hpp"
#include "com/srishticpp/auth/BadCredentialsException.hpp"
#include "com/srishticpp/auth/BearerTokenCredentials.hpp"
#include "com/srishticpp/auth/Permission.hpp"
#include "com/srishticpp/auth/Principal.hpp"
#include "com/srishticpp/auth/Role.hpp"
#include "com/srishticpp/collection/HashSet.hpp"
#include "com/srishticpp/jwt/JwtClaims.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtVerifiedToken.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/Optional.hpp"

using namespace com::srishticpp::auth;
using namespace com::srishticpp::collection;
using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;

namespace com::example::jwt::integration {

struct JwtBearerAuthenticationProvider::Data {
   JwtTokenConsumer dConsumer;

   explicit Data(JwtTokenConsumer consumer)
      : dConsumer(consumer) {
   }
};

JwtBearerAuthenticationProvider::JwtBearerAuthenticationProvider(JwtTokenConsumer consumer)
   : mData(SafePointer<Data>::create(consumer)) {
}

JwtBearerAuthenticationProvider::~JwtBearerAuthenticationProvider() = default;

sbool JwtBearerAuthenticationProvider::supports(const Credentials& credentials) const noexcept {
   return(credentials.credentialType() == CredentialType::BEARER_TOKEN);
}

Authentication JwtBearerAuthenticationProvider::authenticate(const Credentials& credentials) const {
   // Every refusal carries the same message, so a caller cannot tell a
   // malformed token from a forged or expired one.
   if (!supports(credentials)) {
      throw BadCredentialsException("Invalid bearer credential"_s);
   }
   const BearerTokenCredentials& bearer   = Class::cast<BearerTokenCredentials>(credentials);
   const JwtTokenConsumer        consumer = mData->dConsumer;

   return(bearer.token().withValue([consumer](const String& compact) {
         try {
            const JwtVerifiedToken verified = consumer.consume(compact);
            const Optional<String> subject = verified.claims().subject();

            if (!subject.isPresent() || subject.get().isEmpty()) {
               throw BadCredentialsException("Invalid bearer credential"_s);
            }
            HashSet<Role> roles;
            HashSet<Permission> permissions;

            return (Authentication::authenticated(
                       Principal::user(subject.get(), subject.get()),
                       roles, permissions, AuthenticationMethod::bearerToken()));
         } catch (const JwtException&) {
            throw BadCredentialsException("Invalid bearer credential"_s);
         }
      }));
}

String JwtBearerAuthenticationProvider::name() const {
   return("jwt-bearer-example"_s);
}

Array<CredentialType> JwtBearerAuthenticationProvider::supportedCredentialTypes() const {
   return(Array<CredentialType>::of(CredentialType::BEARER_TOKEN));
}
} // namespace com::example::jwt::integration
