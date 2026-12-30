/*
 * Require issuer, audience and expiration before trusting a token.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Require issuer, audience and expiration before trusting a token.
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtAlgorithmPolicy.hpp"
#include "com/srishticpp/jwt/JwtClaims.hpp"
#include "com/srishticpp/jwt/JwtClaimsBuilder.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumer.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumerBuilder.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/jwt/JwtVerifier.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using com::example::jwt::support::ExampleSupport;

namespace com::example::jwt::validation {

/// Consumes a token only after its signature, issuer, audience and expiration check out.
class ClaimsValidationDemo {
public:
   static void main(sunused const Array<String>& args) {
      // No key material in source: the demo skips cleanly when the
      // environment does not supply one.
      if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_HMAC_KEY"_s))) {
         return;
      }

      try {
         const JwtSecretKey key    = ExampleSupport::hmacKey("JWT_EXAMPLE_HMAC_KEY"_s);
         const JwtClaims    claims = JwtClaimsBuilder()
                                     .subject("example-user"_s)
                                     .build();
         const String           compact  = ExampleSupport::hmacIssuer(key, "claims-key"_s).issue(claims);
         const JwtTokenConsumer consumer = JwtTokenConsumer::newBuilder()
                                           .verifier(JwtVerifier::hmac(
                                                        JwtAlgorithm::HS256, key,
                                                        JwtAlgorithmPolicy::only(JwtAlgorithm::HS256)))
                                           .requireIssuer(ExampleSupport::exampleIssuer())
                                           .requireAudience(ExampleSupport::exampleAudience())
                                           .requireExpiration()
                                           .allowedClockSkew(Duration::ofSeconds(30_sl))
                                           .build();

         ExampleSupport::reportVerified(consumer.consume(compact));
         return;
      } catch (const JwtException& exception) {
         System::err.println("JWT validation failed: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("ClaimsValidationDemo failed"_s);
   }
};
} // namespace com::example::jwt::validation

SRISHTI_MAIN(com::example::jwt::validation::ClaimsValidationDemo)
