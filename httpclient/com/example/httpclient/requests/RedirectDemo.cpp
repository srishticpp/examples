// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: follow HTTP redirects automatically.
//
// By default a client may not follow 3xx responses. Enabling redirects makes the
// client transparently chase Location headers (up to maxRedirects) so send()
// returns the final resource, like a forwarded letter delivered to its new
// address. You can switch it on with followRedirects(true) or, for finer
// control, redirectPolicy(RedirectPolicy::ALWAYS()).
//
// This example uses a public redirector (httpbin.org/redirect/2) and needs
// outbound network access; the response's finalUri() shows where we landed.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/client/RedirectPolicy.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
// lang namespace: String, System, Throwable and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpclient::requests {

/// Runnable example: follow HTTP redirects automatically.
class RedirectDemo {
public:
   static void main(sunused const Array<String>& args) {
      // followRedirects(true) and an explicit ALWAYS policy both enable following;
      // we set both here to show the two knobs.
      HttpClient client = HttpClient::newBuilder()
                          .followRedirects(true)
                          .redirectPolicy(RedirectPolicy::ALWAYS())
                          .build();

      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("https://httpbin.org/redirect/2"_s))
         .GET()
         .build();

      try {
         const HttpResponse response = client.send(request);
         System::out.println("final status = "_s + String::valueOf(response.statusCode()));
         System::out.println("final uri = "_s + response.finalUri().toString());
      } catch (const Throwable& error) {
         System::out.println("request failed: "_s + error.getMessage());
      }
   }
};
} // namespace com::example::httpclient::requests

SRISHTI_MAIN(com::example::httpclient::requests::RedirectDemo)
