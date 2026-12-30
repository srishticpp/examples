/*
 * Verify a signed token against a locally supplied JWKS document.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Verify a signed token against a locally supplied JWKS document.
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/jwt/JsonWebKeyParser.hpp"
#include "com/srishticpp/jwt/JsonWebKeyProvider.hpp"
#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtAlgorithmPolicy.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtKeySet.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumer.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumerBuilder.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Charset.hpp"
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

namespace com::example::jwt::keys {

/// Verifies an RS256 token with public keys parsed from a local JWKS document.
class LocalJwksDemo {
public:
   static void main(sunused const Array<String>& args) {
      // No key material in source: the demo skips cleanly when the
      // environment does not supply one.
      if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_LOCAL_JWKS"_s, "JWT_EXAMPLE_SIGNED_TOKEN"_s))) {
         return;
      }

      try {
         const JsonWebKeyProvider provider = JsonWebKeyProvider::of(
            JsonWebKeyParser::defaultParser().parsePublicKeySet(
               ExampleSupport::requiredEnvironment("JWT_EXAMPLE_LOCAL_JWKS"_s)));
         const JwtTokenConsumer consumer = JwtTokenConsumer::newBuilder()
                                           .algorithms(JwtAlgorithmPolicy::only(JwtAlgorithm::RS256))
                                           .keyProvider(provider)
                                           .requireIssuer(ExampleSupport::exampleIssuer())
                                           .requireAudience(ExampleSupport::exampleAudience())
                                           .requireExpiration()
                                           .allowedClockSkew(Duration::ofSeconds(30_sl))
                                           .build();

         ExampleSupport::reportVerified(consumer.consume(
                                           ExampleSupport::requiredEnvironment("JWT_EXAMPLE_SIGNED_TOKEN"_s)));
         return;
      } catch (const JwtException& exception) {
         System::err.println("Local JWKS verification failed: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("LocalJwksDemo failed"_s);
   }
};
} // namespace com::example::jwt::keys

SRISHTI_MAIN(com::example::jwt::keys::LocalJwksDemo)
