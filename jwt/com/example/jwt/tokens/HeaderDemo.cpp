/*
 * Runnable example for building and reading a JwtHeader.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtHeader.hpp"
#include "com/srishticpp/jwt/JwtHeaderBuilder.hpp"

#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;

namespace com::example::jwt::tokens {

/// Builds a JOSE header, reads registered parameters, round-trips it through its
/// JSON object form, and shows that the algorithm is mandatory.
class HeaderDemo {
public:
   static void main(sunused const Array<String>& args) {
      try {
         const JwtHeader header = JwtHeaderBuilder()
                                  .algorithm(JwtAlgorithm::HS256)
                                  .type("JWT"_s)
                                  .keyId("hmac-2024-01"_s)
                                  .build();

         require(header.algorithm() == JwtAlgorithm::HS256, "algorithm"_s);
         require(header.type().isPresent() && header.type().get() == "JWT"_s, "type"_s);
         require(header.keyId().get() == "hmac-2024-01"_s, "key id"_s);
         require(!header.contentType().isPresent(), "no content type"_s);
         require(!header.critical().isPresent(), "no critical headers"_s);

         // Registered parameters round-trip through their JSON object form.
         const JwtHeader restored = JwtHeader::fromJsonObject(header.parameters());
         require(restored.equals(header), "json round-trip"_s);
         require(restored.algorithm() == JwtAlgorithm::HS256, "restored algorithm"_s);

         // Failure: an algorithm is mandatory; building without one is rejected.
         sbool rejected = false;
         try {
            (void)JwtHeaderBuilder().type("JWT"_s).build();
         } catch (const IllegalStateException&) {
            rejected = true;
         }
         require(rejected, "missing algorithm rejected"_s);

         System::out.println("HeaderDemo: OK"_s);
         return;
      } catch (const Exception& failure) {
         System::err.println("HeaderDemo FAILED: "_s + failure.getMessage());
      }
      throw IllegalStateException("HeaderDemo failed"_s);
   }

private:
   static void require(sbool condition, const String& detail) {
      if (!condition) {
         throw IllegalStateException(String::format("check failed: {}"_s, detail));
      }
   }
};
} // namespace com::example::jwt::tokens

SRISHTI_MAIN(com::example::jwt::tokens::HeaderDemo)
