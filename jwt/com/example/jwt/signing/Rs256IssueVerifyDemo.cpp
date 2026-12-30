/*
 * Issue and verify an RS256 token with an RSA key pair from the environment.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Issue and verify an RS256 token with an RSA key pair from the environment.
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

/// Signs a token with an RSA private key (RS256) and verifies it with the public key.
class Rs256IssueVerifyDemo {
public:
   static void main(sunused const Array<String>& args) {
      // No key material in source: the demo skips cleanly when the
      // environment does not supply one.
      if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_RSA_PRIVATE_PEM"_s,
                                                        "JWT_EXAMPLE_RSA_PUBLIC_PEM"_s))) {
         return;
      }

      try {
         const JwtPrivateKey privateKey = JwtPrivateKey::fromPem(
            ExampleSupport::requiredEnvironment("JWT_EXAMPLE_RSA_PRIVATE_PEM"_s));
         const JwtPublicKey publicKey = JwtPublicKey::fromPem(
            ExampleSupport::requiredEnvironment("JWT_EXAMPLE_RSA_PUBLIC_PEM"_s));
         const String compact = ExampleSupport::privateKeyIssuer(JwtAlgorithm::RS256, privateKey)
                                .issue(ExampleSupport::exampleClaims());

         ExampleSupport::reportVerified(ExampleSupport::publicKeyConsumer(JwtAlgorithm::RS256, publicKey)
                                        .consume(compact));
         return;
      } catch (const JwtException& exception) {
         System::err.println("JWT rejected: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("Rs256IssueVerifyDemo failed"_s);
   }
};
} // namespace com::example::jwt::signing

SRISHTI_MAIN(com::example::jwt::signing::Rs256IssueVerifyDemo)
