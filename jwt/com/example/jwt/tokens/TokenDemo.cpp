/*
 * Runnable example for the immutable parsed Jwt value object.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtParser.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/Jwt.hpp"
#include "com/srishticpp/jwt/JwtTokenBuilder.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;

namespace com::example::jwt::tokens {

/// Produces a compact token, parses it into an immutable Jwt, inspects its
/// header and claims, and shows that toString() is redaction-safe. Parsing
/// decodes structure only; it never verifies the signature or trusts claims.
class TokenDemo {
public:
   static void main(sunused const Array<String>& args) {
      try {
         const JwtSecretKey key = JwtSecretKey::of(exampleSecretBytes());

         const String compact = JwtTokenBuilder::newBuilder()
                                .algorithm(JwtAlgorithm::HS256)
                                .keyId("example-key"_s)
                                .subject("example-user"_s)
                                .claim("scope"_s, Json::of("documents.read"_s))
                                .signWith(key)
                                .compact();

         const Jwt token = JwtParser::defaultParser().parse(compact);

         require(token.header().algorithm() == JwtAlgorithm::HS256, "header algorithm"_s);
         require(token.header().keyId().get() == "example-key"_s, "header key id"_s);
         require(token.claims().subject().get() == "example-user"_s, "subject"_s);
         require(token.compact() == compact, "compact round-trip"_s);
         require(token.encodedHeader().length() > 0_si &&
                 token.encodedPayload().length() > 0_si &&
                 token.encodedSignature().length() > 0_si, "three non-empty segments"_s);

         // toString() is deliberately redacted: it never leaks decoded claims.
         require(!token.toString().contains("example-user"_s), "redacted toString"_s);

         // Failure: a structurally malformed compact token is rejected.
         sbool rejected = false;
         try {
            (void)JwtParser::defaultParser().parse("not-a-jwt"_s);
         } catch (const JwtException&) {
            rejected = true;
         }
         require(rejected, "malformed token rejected"_s);

         System::out.println("TokenDemo: OK"_s);
         return;
      } catch (const Exception& failure) {
         System::err.println("TokenDemo FAILED: "_s + failure.getMessage());
      }
      throw IllegalStateException("TokenDemo failed"_s);
   }

private:
   static void require(sbool condition, const String& detail) {
      if (!condition) {
         throw IllegalStateException(String::format("check failed: {}"_s, detail));
      }
   }

   // A deterministic, clearly non-production HMAC secret. Never use fixed bytes
   // like these for a real key.
   static Array<subyte> exampleSecretBytes() {
      DynamicArray<subyte> bytes(32_si);

      for (sint index = 0_si; index < 32_si; ++index) {
         bytes.add(static_cast<subyte>(index + 1_si));
      }
      return(bytes.releaseAsArray());
   }
};
} // namespace com::example::jwt::tokens

SRISHTI_MAIN(com::example::jwt::tokens::TokenDemo)
