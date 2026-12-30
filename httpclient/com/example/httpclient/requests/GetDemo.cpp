// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: perform a synchronous HTTP GET and print the result.
//
// HttpClient is the Java-style HttpClient analogue: build a client, build an
// immutable request, then send() it and read the response. send() blocks until
// the round-trip completes, mirroring java.net.http.HttpClient.
//
// This example talks to a public endpoint (https://example.com), so it needs
// outbound network access to succeed; without it send() throws.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
// lang namespace: String, System, Throwable and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpclient::requests {

/// Runnable example: perform a synchronous HTTP GET and print the result.
class GetDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpClient client = HttpClient::newHttpClient();

      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("https://example.com"_s))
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
} // namespace com::example::httpclient::requests

SRISHTI_MAIN(com::example::httpclient::requests::GetDemo)
