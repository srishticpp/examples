/*
 * Verify tokens against a key set holding a current and a retired key.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Verify tokens against a key set holding a current and a retired key.
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtAlgorithmPolicy.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtKeyId.hpp"
#include "com/srishticpp/jwt/JwtKeySet.hpp"
#include "com/srishticpp/jwt/JwtKeySetBuilder.hpp"
#include "com/srishticpp/jwt/JwtKeyUse.hpp"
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

/// Signs with the current key and verifies through a key set that still trusts the retired one.
class KeyRotationDemo {
public:
   static void main(sunused const Array<String>& args) {
      // No key material in source: the demo skips cleanly when the
      // environment does not supply one.
      if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_HMAC_KEY_CURRENT"_s,
                                                        "JWT_EXAMPLE_HMAC_KEY_RETIRED"_s))) {
         return;
      }

      try {
         const Array<subyte> currentBytes = ExampleSupport::requiredEnvironment(
            "JWT_EXAMPLE_HMAC_KEY_CURRENT"_s).getBytes(Charset::UTF_8);
         const Array<subyte> retiredBytes = ExampleSupport::requiredEnvironment(
            "JWT_EXAMPLE_HMAC_KEY_RETIRED"_s).getBytes(Charset::UTF_8);
         const JwtSecretKey signingKey = JwtSecretKey::of(
            currentBytes, JwtKeyId::of("current"_s), JwtKeyUse::SIGN);
         const JwtKeySet snapshot = JwtKeySet::newBuilder()
                                    .add("current"_s, JwtSecretKey::of(
                                            currentBytes, JwtKeyId::of("current"_s),
                                            JwtKeyUse::VERIFY))
                                    .add("retired"_s, JwtSecretKey::of(
                                            retiredBytes, JwtKeyId::of("retired"_s),
                                            JwtKeyUse::VERIFY))
                                    .build();
         const String compact = ExampleSupport::hmacIssuer(signingKey, "current"_s)
                                .issue(ExampleSupport::exampleClaims());
         const JwtTokenConsumer consumer = JwtTokenConsumer::newBuilder()
                                           .algorithms(JwtAlgorithmPolicy::only(JwtAlgorithm::HS256))
                                           .keyProvider(snapshot)
                                           .requireIssuer(ExampleSupport::exampleIssuer())
                                           .requireAudience(ExampleSupport::exampleAudience())
                                           .requireExpiration()
                                           .allowedClockSkew(Duration::ofSeconds(30_sl))
                                           .build();

         ExampleSupport::reportVerified(consumer.consume(compact));
         return;
      } catch (const JwtException& exception) {
         System::err.println("JWT rotation check failed: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("KeyRotationDemo failed"_s);
   }
};
} // namespace com::example::jwt::keys

SRISHTI_MAIN(com::example::jwt::keys::KeyRotationDemo)
