// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: answering HTTP authentication challenges.
//
// An HttpAuthenticator supplies credentials on demand: when the server replies
// 401 with a WWW-Authenticate challenge, the client calls the authenticator and
// retries with the right Authorization header. HttpCredentialsAuthenticator is
// the built-in username/password (Basic) implementation. Unlike a static default
// header, it only sends credentials when actually challenged. Java analogy:
// java.net.Authenticator.
//
// This example hits a public endpoint that requires Basic auth, so it needs
// outbound network access to succeed.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpAuthenticator.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpCredentialsAuthenticator.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
using namespace com::srishticpp::lang;

namespace com::example::httpclient::authentication {

/// Runnable example: answering HTTP authentication challenges.
class BasicAuthDemo {
public:
   static void main(sunused const Array<String>& args) {
      // The authenticator responds to challenges with these credentials.
      SafePointer<HttpAuthenticator> authenticator(
         SafePointer<HttpCredentialsAuthenticator>::create("user"_s,
                                                           "passwd"_s));
      HttpClient client =
         HttpClient::newBuilder().authenticator(authenticator).build();

      // httpbin's /basic-auth/<user>/<passwd> returns 200 only with valid creds.
      const HttpRequest request =
         HttpRequest::newBuilder(
            URI::create("https://httpbin.org/basic-auth/user/passwd"_s))
         .GET()
         .build();

      try {
         const HttpResponse response = client.send(request);
         System::out.println("status = "_s + String::valueOf(response.statusCode()));
         System::out.println(response.bodyAsString());
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::authentication

SRISHTI_MAIN(com::example::httpclient::authentication::BasicAuthDemo)
