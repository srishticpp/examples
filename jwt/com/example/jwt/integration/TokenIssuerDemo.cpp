/*
 * Runnable example for issuing signed tokens with JwtTokenIssuer.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/jwt/FixedJwtClock.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtClaimsBuilder.hpp"
#include "com/srishticpp/jwt/JwtParser.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/Jwt.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuerBuilder.hpp"

#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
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

/// Issues a token from a deterministic key and a fixed clock, verifies the
/// generated registered claims (iat/exp/jti) by parsing the result, and shows
/// that protected-claim overrides and excessive lifetimes are rejected.
class TokenIssuerDemo {
public:
   static void main(sunused const Array<String>& args) {
      try {
         const JwtSecretKey key      = JwtSecretKey::of(exampleSecretBytes());
         const Instant      fixedNow = Instant::ofEpochMillis(1700000000000_sl);

         const JwtTokenIssuer issuer =
            JwtTokenIssuer::newBuilder()
            .algorithm(JwtAlgorithm::HS256)
            .signingKey(key)
            .keyId("example-key"_s)
            .issuer("https://issuer.example"_s)
            .defaultAudience("srishti-example-api"_s)
            .tokenLifetime(Duration::ofMinutes(5_sl))
            .clock(SafePointer<FixedJwtClock>::create(fixedNow))
            .build();

         const String compact =
            issuer.issue(JwtClaimsBuilder().subject("example-user"_s).build());
         const Jwt token = JwtParser::defaultParser().parse(compact);

         require(token.header().keyId().get() == "example-key"_s, "header key id"_s);
         require(token.claims().issuer().get() == "https://issuer.example"_s, "issuer stamped"_s);
         require(token.claims().audience().contains("srishti-example-api"_s), "audience stamped"_s);
         require(token.claims().subject().get() == "example-user"_s, "subject preserved"_s);
         require(token.claims().issuedAt().get().equals(fixedNow), "iat = fixed clock"_s);
         require(token.claims().expirationTime().isPresent(), "exp generated"_s);
         require(token.claims().expirationTime().get().equals(Instant::ofEpochMillis(1700000300000_sl)),
                 "exp = now + 5 minutes"_s);
         require(token.claims().jwtId().isPresent(), "jti generated"_s);

         // Failure: the issuer owns protected claims; a caller override is rejected.
         sbool overrideRejected = false;
         try {
            (void)issuer.issue(JwtClaimsBuilder().issuer("attacker"_s).build());
         } catch (const IllegalArgumentException&) {
            overrideRejected = true;
         }
         require(overrideRejected, "protected issuer override rejected"_s);

         // Failure: an excessive token lifetime is rejected at configuration time.
         sbool lifetimeRejected = false;
         try {
            (void)JwtTokenIssuer::newBuilder().tokenLifetime(Duration::ofHours(25_sl));
         } catch (const IllegalArgumentException&) {
            lifetimeRejected = true;
         }
         require(lifetimeRejected, "excessive lifetime rejected"_s);

         System::out.println("TokenIssuerDemo: OK"_s);
         return;
      } catch (const Exception& failure) {
         System::err.println("TokenIssuerDemo FAILED: "_s + failure.getMessage());
      }
      throw IllegalStateException("TokenIssuerDemo failed"_s);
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
};
} // namespace com::example::jwt::integration

SRISHTI_MAIN(com::example::jwt::integration::TokenIssuerDemo)
