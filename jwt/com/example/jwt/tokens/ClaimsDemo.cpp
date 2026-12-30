/*
 * Runnable example for building and reading JwtClaims.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/jwt/JwtClaims.hpp"
#include "com/srishticpp/jwt/JwtClaimsBuilder.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Instant.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;

namespace com::example::jwt::tokens {

/// Builds an immutable claims set, reads registered and custom claims back, and
/// shows that absent claims are reported as empty Optionals rather than errors.
class ClaimsDemo {
public:
   static void main(sunused const Array<String>& args) {
      try {
         // Deterministic whole-second instants keep the example reproducible.
         const Instant issuedAt  = Instant::ofEpochMillis(1700000000000_sl);
         const Instant expiresAt = Instant::ofEpochMillis(1700000300000_sl);

         const JwtClaims claims = JwtClaimsBuilder()
                                  .issuer("https://issuer.example"_s)
                                  .subject("example-user"_s)
                                  .audience("srishti-example-api"_s)
                                  .issuedAt(issuedAt)
                                  .expiresAt(expiresAt)
                                  .claim("scope"_s, Json::of("documents.read"_s))
                                  .claim("tier"_s, Json::of(3_si))
                                  .build();

         require(claims.subject().isPresent(), "subject present"_s);
         require(claims.subject().get() == "example-user"_s, "subject value"_s);
         require(claims.issuer().get() == "https://issuer.example"_s, "issuer value"_s);
         require(claims.audience().contains("srishti-example-api"_s), "audience membership"_s);
         require(claims.issuedAt().get().equals(issuedAt), "iat round-trip"_s);
         require(claims.expirationTime().get().equals(expiresAt), "exp round-trip"_s);
         require(claims.contains("scope"_s), "custom scope present"_s);
         require(claims.claim("tier"_s).isPresent(), "custom tier present"_s);

         // Absent claims are reported as absent Optionals, never as errors.
         require(!claims.contains("role"_s), "absent claim not contained"_s);
         require(!claims.claim("role"_s).isPresent(), "absent claim optional empty"_s);

         // An empty claims set has no registered claims but is still valid.
         const JwtClaims empty = JwtClaims::empty();
         require(!empty.subject().isPresent(), "empty subject absent"_s);
         require(empty.audience().isEmpty(), "empty audience"_s);

         System::out.println("ClaimsDemo: OK"_s);
         return;
      } catch (const Exception& failure) {
         System::err.println("ClaimsDemo FAILED: "_s + failure.getMessage());
      }
      throw IllegalStateException("ClaimsDemo failed"_s);
   }

private:
   static void require(sbool condition, const String& detail) {
      if (!condition) {
         throw IllegalStateException(String::format("check failed: {}"_s, detail));
      }
   }
};
} // namespace com::example::jwt::tokens

SRISHTI_MAIN(com::example::jwt::tokens::ClaimsDemo)
