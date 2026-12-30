/*
 * Shared key, issuer and consumer helpers for the JWT examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/* Definitions of the helpers every environment-keyed JWT example shares. */
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/jwt/JwtAlgorithmPolicy.hpp"
#include "com/srishticpp/jwt/JwtAlgorithms.hpp"
#include "com/srishticpp/jwt/JwtClaimsBuilder.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumerBuilder.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuerBuilder.hpp"
#include "com/srishticpp/jwt/JwtVerifier.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;

namespace com::example::jwt::support {

String ExampleSupport::exampleIssuer() {
   return("https://issuer.example"_s);
}

String ExampleSupport::exampleAudience() {
   return("srishti-example-api"_s);
}

sbool ExampleSupport::configured(const Array<String>& names) {
   // Room for every name; what it holds is the ones the environment does not set.
   DynamicArray<String> missing(names.length());

   for (sint i = 0_si; i < names.length(); ++i) {
      const String value = System::getEnv(names[i]);
      if (value.isNull() || value.isEmpty()) {
         missing.add(names[i]);
      }
   }
   if (missing.size() == 0_si) {
      return(true);
   }

   System::out.println("Not configured; skipping. Set:"_s);
   for (sint i = 0_si; i < missing.size(); ++i) {
      System::out.println("  "_s + missing[i]);
   }
   return(false);
}

String ExampleSupport::requiredEnvironment(const String& name) {
   const String value = System::getEnv(name);

   if (value.isNull() || value.isEmpty()) {
      throw IllegalStateException(String::format("Required example environment variable is missing: {}"_s, name));
   }
   return(value);
}

JwtSecretKey ExampleSupport::hmacKey(const String& environmentName) {
   return(JwtSecretKey::of(requiredEnvironment(environmentName).getBytes(Charset::UTF_8)));
}

JwtClaims ExampleSupport::exampleClaims() {
   return(JwtClaimsBuilder().subject("example-user"_s).build());
}

JwtTokenIssuer ExampleSupport::hmacIssuer(const JwtSecretKey& key, const String& keyId) {
   return(JwtTokenIssuer::newBuilder()
          .algorithm(JwtAlgorithm::HS256)
          .signingKey(key)
          .keyId(keyId)
          .issuer(exampleIssuer())
          .defaultAudience(exampleAudience())
          .tokenLifetime(Duration::ofMinutes(5_sl))
          .build());
}

JwtTokenIssuer ExampleSupport::privateKeyIssuer(JwtAlgorithm algorithm, const JwtPrivateKey& key) {
   return(JwtTokenIssuer::newBuilder()
          .algorithm(algorithm)
          .signingKey(key)
          .keyId("example-key"_s)
          .issuer(exampleIssuer())
          .defaultAudience(exampleAudience())
          .tokenLifetime(Duration::ofMinutes(5_sl))
          .build());
}

JwtTokenConsumer ExampleSupport::hmacConsumer(const JwtSecretKey& key) {
   const JwtAlgorithmPolicy policy = JwtAlgorithmPolicy::only(JwtAlgorithm::HS256);

   return(JwtTokenConsumer::newBuilder()
          .verifier(JwtVerifier::hmac(JwtAlgorithm::HS256, key, policy))
          .requireIssuer(exampleIssuer())
          .requireAudience(exampleAudience())
          .requireExpiration()
          .allowedClockSkew(Duration::ofSeconds(30_sl))
          .build());
}

JwtTokenConsumer ExampleSupport::publicKeyConsumer(JwtAlgorithm algorithm, const JwtPublicKey& key) {
   const JwtAlgorithmPolicy policy   = JwtAlgorithmPolicy::only(algorithm);
   const JwtVerifier        verifier = algorithm == JwtAlgorithm::RS256
                             ? JwtVerifier::rsa(algorithm, key, policy)
                             : algorithm == JwtAlgorithm::PS256
                             ? JwtVerifier::rsaPss(algorithm, key, policy)
                             : JwtVerifier::ecdsa(algorithm, key, policy);

   return(JwtTokenConsumer::newBuilder()
          .verifier(verifier)
          .requireIssuer(exampleIssuer())
          .requireAudience(exampleAudience())
          .requireExpiration()
          .allowedClockSkew(Duration::ofSeconds(30_sl))
          .build());
}

void ExampleSupport::reportVerified(const JwtVerifiedToken& verified) {
   const Optional<String> subject = verified.claims().subject();

   System::out.println("verified JWT subject: "_s +
                       (subject.isPresent() ? subject.get() : "<absent>"_s));
   System::out.println("verified algorithm: "_s +
                       JwtAlgorithms::name(verified.verifiedAlgorithm()));
}
} // namespace com::example::jwt::support
