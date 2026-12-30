// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: automatic cookie handling with a CookieManager.
//
// Attach a CookieManager and the client transparently stores Set-Cookie values
// from responses and replays the matching Cookie header on later requests to the
// same origin -- exactly what a browser does to keep you logged in. The policy
// decides which cookies to accept (ACCEPT_ALL here; ACCEPT_ORIGINAL_SERVER and
// ACCEPT_NONE are stricter). Java analogy: java.net.CookieManager + CookieStore.
//
// This example talks to a public endpoint that sets a cookie, so it needs
// outbound network access to succeed.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/CookieManager.hpp"
#include "com/srishticpp/http/client/CookiePolicy.hpp"
#include "com/srishticpp/http/client/CookieStore.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
using namespace com::srishticpp::lang;

namespace com::example::httpclient::cookies {

/// Runnable example: automatic cookie handling with a CookieManager.
class CookieDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A manager backed by an in-memory store that accepts every cookie.
      CookieManager cookies(CookieStore(), CookiePolicy::ACCEPT_ALL());
      HttpClient    client = HttpClient::newBuilder().cookieManager(cookies).build();

      const HttpRequest request =
         HttpRequest::newBuilder(
            URI::create("https://httpbin.org/cookies/set?demo=srishti"_s))
         .GET()
         .build();

      try {
         const HttpResponse response = client.send(request);
         System::out.println("status = "_s + String::valueOf(response.statusCode()));
         // After the round-trip the Set-Cookie value is captured in the store.
         const sint stored = client.cookieManager().cookieStore().cookies().length();
         System::out.println("cookies stored = "_s + stored);
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::cookies

SRISHTI_MAIN(com::example::httpclient::cookies::CookieDemo)
