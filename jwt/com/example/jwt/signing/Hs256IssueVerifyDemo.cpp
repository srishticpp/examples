/*
 * Issue and verify an HS256 token with a shared secret from the environment.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Issue and verify an HS256 token with a shared secret from the environment.
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/jwt/JwtAlgorithm.hpp"
#include "com/srishticpp/jwt/JwtException.hpp"
#include "com/srishticpp/jwt/JwtPrivateKey.hpp"
#include "com/srishticpp/jwt/JwtPublicKey.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/JwtTokenConsumer.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;
using com::example::jwt::support::ExampleSupport;

namespace com::example::jwt::signing {

/// Signs a token with HS256 and verifies it with the same shared secret.
class Hs256IssueVerifyDemo {
public:
   static void main(sunused const Array<String>& args) {
      // No key material in source: the demo skips cleanly when the
      // environment does not supply one.
      if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_HMAC_KEY"_s))) {
         return;
      }

      try {
         const JwtSecretKey key     = ExampleSupport::hmacKey("JWT_EXAMPLE_HMAC_KEY"_s);
         const String       compact = ExampleSupport::hmacIssuer(key, "hmac-current"_s)
                                      .issue(ExampleSupport::exampleClaims());

         ExampleSupport::reportVerified(ExampleSupport::hmacConsumer(key).consume(compact));
         return;
      } catch (const JwtException& exception) {
         System::err.println("JWT rejected: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("Hs256IssueVerifyDemo failed"_s);
   }
};
} // namespace com::example::jwt::signing

SRISHTI_MAIN(com::example::jwt::signing::Hs256IssueVerifyDemo)
