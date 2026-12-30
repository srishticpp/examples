/*
 * Authenticate a bearer credential through a JWT-backed AuthenticationProvider.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Authenticate a bearer credential through a JWT-backed AuthenticationProvider.
#include "com/example/jwt/integration/JwtBearerAuthenticationProvider.hpp"
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationException.hpp"
#include "com/srishticpp/auth/BearerTokenCredentials.hpp"
#include "com/srishticpp/jwt/JwtSecretKey.hpp"
#include "com/srishticpp/jwt/JwtTokenIssuer.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Exception.hpp"
#include "com/srishticpp/lang/IllegalStateException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/SecretString.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::auth;
using namespace com::srishticpp::jwt;
using namespace com::srishticpp::lang;
using com::example::jwt::support::ExampleSupport;

namespace com::example::jwt::integration {

/// Authenticates a bearer credential through JwtBearerAuthenticationProvider.
class AuthProviderAdapterDemo {
public:
   static void main(sunused const Array<String>& args) {
      // No key material in source: the demo skips cleanly when the
      // environment does not supply one.
      if (!ExampleSupport::configured(Array<String>::of("JWT_EXAMPLE_HMAC_KEY"_s))) {
         return;
      }

      try {
         const JwtSecretKey key = ExampleSupport::hmacKey("JWT_EXAMPLE_HMAC_KEY"_s);
         const SafePointer<JwtBearerAuthenticationProvider> provider =
            SafePointer<JwtBearerAuthenticationProvider>::create(ExampleSupport::hmacConsumer(key));
         const String compact = ExampleSupport::hmacIssuer(key, "auth-adapter-key"_s)
                                .issue(ExampleSupport::exampleClaims());
         const BearerTokenCredentials credentials(SecretString::of(compact));
         const Authentication         authentication = provider->authenticate(credentials);

         System::out.println("authenticated principal: "_s + authentication.principal().id());
         return;
      } catch (const AuthenticationException& exception) {
         System::err.println("Bearer authentication failed: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("AuthProviderAdapterDemo failed"_s);
   }
};
} // namespace com::example::jwt::integration

SRISHTI_MAIN(com::example::jwt::integration::AuthProviderAdapterDemo)
