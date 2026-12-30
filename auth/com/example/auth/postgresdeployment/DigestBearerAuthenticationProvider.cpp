/*
 * Bearer-token authentication that compares an HMAC of the token in constant time.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/auth/postgresdeployment/DigestBearerAuthenticationProvider.hpp"
#include "com/srishticpp/auth/AuthenticationMethod.hpp"
#include "com/srishticpp/auth/BadCredentialsException.hpp"
#include "com/srishticpp/auth/BearerTokenCredentials.hpp"
#include "com/srishticpp/auth/CredentialType.hpp"
#include "com/srishticpp/crypto/Mac.hpp"
#include "com/srishticpp/crypto/SecretKeySpec.hpp"
#include "com/srishticpp/security/SecureRandom.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Class.hpp"
#include "com/srishticpp/lang/NativeObjects.hpp"

namespace com::example::auth::postgresdeployment {

using namespace com::srishticpp::auth;
using com::srishticpp::crypto::Mac;
using com::srishticpp::crypto::SecretKeySpec;
using com::srishticpp::security::SecureRandom;

struct DigestBearerAuthenticationProvider::Data {
   explicit Data(Authentication verifiedIdentity)
      : dVerifierKey(SecureRandom().generateSeed(32_si), "HmacSHA256"_s),
      dVerifiedIdentity(NativeObjects::move(verifiedIdentity)) {
   }

   SecretKeySpec  dVerifierKey;
   Array<subyte>  dExpectedTag;
   Authentication dVerifiedIdentity;
};

DigestBearerAuthenticationProvider::DigestBearerAuthenticationProvider(
   const SecretString& externallyIssuedToken,
   Authentication verifiedIdentity)
   : mData(SafePointer<Data>::create(NativeObjects::move(verifiedIdentity))) {
   const SecretKeySpec key = mData->dVerifierKey;

   mData->dExpectedTag = externallyIssuedToken.withValue([&key](const String& token) {
         Mac mac = Mac::getInstance("HmacSHA256"_s);

         mac.init(key);
         return(mac.doFinal(token.getBytes()));
      });
}

sbool DigestBearerAuthenticationProvider::supports(const Credentials& credentials) const noexcept {
   return(credentials.credentialType() == CredentialType::BEARER_TOKEN);
}

Authentication DigestBearerAuthenticationProvider::authenticate(const Credentials& credentials) const {
   if (!supports(credentials)) {
      throw BadCredentialsException("Invalid bearer token"_s);
   }
   const BearerTokenCredentials& bearer = Class::cast<BearerTokenCredentials>(credentials);
   const SecretKeySpec           key    = mData->dVerifierKey;
   const Array<subyte>           tag    = mData->dExpectedTag;
   const sbool verified = bearer.token().withValue([&key, &tag](const String& token) {
         Mac mac = Mac::getInstance("HmacSHA256"_s);

         mac.init(key);
         mac.update(token.getBytes());
         return(mac.verify(tag));
      });

   if (!verified) {
      throw BadCredentialsException("Invalid bearer token"_s);
   }
   const Authentication& identity = mData->dVerifiedIdentity;

   return(Authentication::authenticated(identity.principal(), identity.roles(), identity.permissions(),
                                        AuthenticationMethod::bearerToken()));
}

String DigestBearerAuthenticationProvider::name() const {
   return("external-bearer"_s);
}

sbool DigestBearerAuthenticationProvider::isNull() const {
   return(!mData);
}
} // namespace com::example::auth::postgresdeployment
