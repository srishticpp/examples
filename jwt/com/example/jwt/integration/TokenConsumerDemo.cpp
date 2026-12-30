/*
 * Runnable example for the secure JwtTokenConsumer verification pipeline.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/jwt/FixedJwtClock.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtAlgorithmPolicy.hpp"
#include "com/srishticpp/jwt/JwtClaimValidationException.hpp"
#include "com/srishticpp/jwt/JwtClaimsBuilder.hpp"
#include "com/srishticpp/jwt/JwtExpiredException.hpp"
#include "com/srishticpp/jwt/JwtKeyId.hpp"
#include "com/srishticpp/jwt/JwtKeyUse.hpp"
#include "com/srishticpp/jwt/JwtParser.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/JwtSignatureVerificationException.hpp"
#include "com/srishticpp/jwt/Jwt.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumer.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumerBuilder.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuerBuilder.hpp"
#include "com/srishticpp/jwt/JwtVerifiedToken.hpp"
#include "com/srishticpp/jwt/JwtVerifier.hpp"

#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/time/Instant.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;

namespace com::example::jwt::integration {

/// Issues a token and consumes it through the full trust pipeline: signature
/// verification under an algorithm allowlist, then issuer/audience/expiration
/// checks. Only after all of that are the claims trusted. Also exercises the
/// tampered-signature, wrong-issuer, and expired-token rejection paths.
class TokenConsumerDemo {
public:
   static void main(sunused const Array<String>& args) {
      try {
         const JwtSecretKey key =
            JwtSecretKey::of(exampleSecretBytes(), JwtKeyId::of("example-key"_s),
                             JwtKeyUse::SIGN_AND_VERIFY);
         const Instant fixedNow = Instant::ofEpochMillis(1700000000000_sl);

         const JwtTokenIssuer   issuer   = issuerFor(key, ISSUER, fixedNow);
         const JwtTokenConsumer consumer = consumerAt(key, fixedNow);

         const String compact =
            issuer.issue(JwtClaimsBuilder().subject("example-user"_s).build());

         // Success path: claims are trusted only after verification succeeds.
         const JwtVerifiedToken verified = consumer.consume(compact);
         require(verified.verifiedAlgorithm() == JwtAlgorithm::HS256, "verified algorithm"_s);
         require(verified.verifiedKeyId().value().get() == "example-key"_s, "verified key id"_s);
         require(verified.claims().subject().get() == "example-user"_s, "trusted subject"_s);
         require(verified.claims().issuer().get() == ISSUER, "trusted issuer"_s);

         // Failure 1: a tampered signature is rejected before any claim is trusted.
         const Jwt    parsed     = JwtParser::defaultParser().parse(compact);
         const String flippedSig = (parsed.encodedSignature().startsWith("A"_s) ?
                                    "B"_s : "A"_s) +
                                   parsed.encodedSignature().substring(1_si);
         const String tampered = String::format(
            "{}.{}.{}"_s,
            parsed.encodedHeader(), parsed.encodedPayload(), flippedSig);
         sbool tamperRejected = false;
         try {
            (void)consumer.consume(tampered);
         } catch (const JwtSignatureVerificationException&) {
            tamperRejected = true;
         }
         require(tamperRejected, "tampered signature rejected"_s);

         // Failure 2: a validly-signed token from a different issuer is rejected.
         const String foreign =
            issuerFor(key, "https://evil.example"_s, fixedNow)
            .issue(JwtClaimsBuilder().subject("mallory"_s).build());
         sbool issuerRejected = false;
         try {
            (void)consumer.consume(foreign);
         } catch (const JwtClaimValidationException&) {
            issuerRejected = true;
         }
         require(issuerRejected, "wrong issuer rejected"_s);

         // Failure 3: an expired token is rejected once the clock passes exp + skew.
         const JwtTokenConsumer laterConsumer =
            consumerAt(key, Instant::ofEpochMillis(1700000600000_sl));
         sbool expiredRejected = false;
         try {
            (void)laterConsumer.consume(compact);
         } catch (const JwtExpiredException&) {
            expiredRejected = true;
         }
         require(expiredRejected, "expired token rejected"_s);

         System::out.println("TokenConsumerDemo: OK"_s);
         return;
      } catch (const Exception& failure) {
         System::err.println("TokenConsumerDemo FAILED: "_s + failure.getMessage());
      }
      throw IllegalStateException("TokenConsumerDemo failed"_s);
   }

private:
   static void require(sbool condition, const String& detail) {
      if (!condition) {
         throw IllegalStateException(String::format("check failed: {}"_s, detail));
      }
   }

   // A deterministic, clearly non-production HMAC secret.
   static Array<subyte> exampleSecretBytes() {
      DynamicArray<subyte> bytes(32_si);

      for (sint index = 0_si; index < 32_si; ++index) {
         bytes.add(static_cast<subyte>(index + 1_si));
      }
      return(bytes.releaseAsArray());
   }

   /// The issuer the demo signs with and the consumer requires.
   static const String ISSUER;
   /// The audience the demo signs for and the consumer requires.
   static const String AUDIENCE;

   // A HMAC issuer bound to a fixed clock and a labelled signing key.
   static JwtTokenIssuer issuerFor(const JwtSecretKey& key, const String& issuer, const Instant& now) {
      return(JwtTokenIssuer::newBuilder()
             .algorithm(JwtAlgorithm::HS256)
             .signingKey(key)
             .keyId("example-key"_s)
             .issuer(issuer)
             .defaultAudience(AUDIENCE)
             .tokenLifetime(Duration::ofMinutes(5_sl))
             .clock(SafePointer<FixedJwtClock>::create(now))
             .build());
   }

   // A consumer that verifies the signature under an explicit algorithm allowlist
   // and enforces issuer, audience, and expiration before any claim is trusted.
   static JwtTokenConsumer consumerAt(const JwtSecretKey& key, const Instant& now) {
      return(JwtTokenConsumer::builder()
             .verifier(JwtVerifier::hmac(JwtAlgorithm::HS256, key,
                                         JwtAlgorithmPolicy::only(JwtAlgorithm::HS256)))
             .requireIssuer(ISSUER)
             .requireAudience(AUDIENCE)
             .requireExpiration()
             .allowedClockSkew(Duration::ofSeconds(30_sl))
             .clock(SafePointer<FixedJwtClock>::create(now))
             .build());
   }
};

const String TokenConsumerDemo::ISSUER("https://issuer.example");
const String TokenConsumerDemo::AUDIENCE("srishti-example-api");
} // namespace com::example::jwt::integration

SRISHTI_MAIN(com::example::jwt::integration::TokenConsumerDemo)
