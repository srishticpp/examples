/*
 * Runnable example for strict, verification-free JWT parsing.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtParseOptions.hpp"
#include "com/srishticpp/jwt/JwtParser.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/Jwt.hpp"
#include "com/srishticpp/jwt/JwtTokenBuilder.hpp"

#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;

namespace com::example::jwt::tokens {

/// Parses a compact token with the strict default parser, shows that parsing
/// never verifies the signature, exposes the configured bounds, and rejects
/// malformed input.
class ParserDemo {
public:
   static void main(sunused const Array<String>& args) {
      try {
         const JwtSecretKey key = JwtSecretKey::of(exampleSecretBytes());

         const String compact = JwtTokenBuilder::newBuilder()
                                .algorithm(JwtAlgorithm::HS256)
                                .keyId("example-key"_s)
                                .issuer("https://issuer.example"_s)
                                .signWith(key)
                                .compact();

         const JwtParser parser = JwtParser::defaultParser();
         const Jwt       token  = parser.parse(compact);
         require(token.header().algorithm() == JwtAlgorithm::HS256, "parsed algorithm"_s);
         require(token.claims().issuer().get() == "https://issuer.example"_s, "parsed issuer"_s);

         // Parsing does NOT verify the signature: a token with a corrupted
         // signature still parses. Verification is a separate, explicit step.
         const String flippedSignature =
            (token.encodedSignature().startsWith("A"_s) ? "B"_s : "A"_s) +
            token.encodedSignature().substring(1_si);
         const Jwt corrupted = parser.parse(String::format(
                                               "{}.{}.{}"_s,
                                               token.encodedHeader(), token.encodedPayload(), flippedSignature));
         require(corrupted.header().algorithm() == JwtAlgorithm::HS256,
                 "parsed despite corrupted signature"_s);

         // A parser can be created from explicit bounds; the defaults are positive.
         const JwtParser bounded = JwtParser::withOptions(JwtParseOptions::defaults());
         require(bounded.options().maxTokenBytes() > 0_sl, "positive token byte bound"_s);

         // Failure: structurally malformed / non-Base64URL input is rejected.
         sbool rejected = false;
         try {
            (void)parser.parse("only.two"_s);
         } catch (const JwtException&) {
            rejected = true;
         }
         require(rejected, "malformed token rejected"_s);

         System::out.println("ParserDemo: OK"_s);
         return;
      } catch (const Exception& failure) {
         System::err.println("ParserDemo FAILED: "_s + failure.getMessage());
      }
      throw IllegalStateException("ParserDemo failed"_s);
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
} // namespace com::example::jwt::tokens

SRISHTI_MAIN(com::example::jwt::tokens::ParserDemo)
