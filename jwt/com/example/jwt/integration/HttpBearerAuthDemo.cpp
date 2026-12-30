/*
 * Wire a JWT-backed provider into an HTTP BearerAuthenticationFilter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Wire a JWT-backed provider into an HTTP BearerAuthenticationFilter.
#include "com/example/jwt/integration/JwtBearerAuthenticationProvider.hpp"
#include "com/example/jwt/support/ExampleSupport.hpp"

#include "com/srishticpp/auth/Authentication.hpp"
#include "com/srishticpp/auth/AuthenticationException.hpp"
#include "com/srishticpp/auth/AuthenticatorBuilder.hpp"
#include "com/srishticpp/auth/BearerTokenCredentials.hpp"
#include "com/srishticpp/http/server/BearerAuthenticationFilter.hpp"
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
using namespace com::srishticpp::http::server;
using com::example::jwt::support::ExampleSupport;

namespace com::example::jwt::integration {

/// Builds an Authenticator over JwtBearerAuthenticationProvider and hands it to the HTTP bearer filter.
class HttpBearerAuthDemo {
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
         const Authenticator authenticator = Authenticator::builder()
                                             .addProvider(provider)
                                             .build();
         const BearerAuthenticationFilter filter(authenticator);
         const String compact = ExampleSupport::hmacIssuer(key, "http-bearer-key"_s)
                                .issue(ExampleSupport::exampleClaims());
         const BearerTokenCredentials credentials(SecretString::of(compact));
         const Authentication         authentication = authenticator.authenticate(credentials);

         System::out.println("HTTP bearer filter configured for principal: "_s +
                             authentication.principal().id());
         System::out.println(filter.toString());
         return;
      } catch (const AuthenticationException& exception) {
         System::err.println("HTTP bearer authentication failed: "_s + exception.getMessage());
      } catch (const Exception& exception) {
         System::err.println("Example configuration failed: "_s + exception.getMessage());
      }
      throw IllegalStateException("HttpBearerAuthDemo failed"_s);
   }
};
} // namespace com::example::jwt::integration

SRISHTI_MAIN(com::example::jwt::integration::HttpBearerAuthDemo)
