// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Client: POST a JSON request body with a content-type header.
//
// A request body is modelled by HttpBody (like Java's BodyPublishers): build
// the bytes/string once and hand them to the builder's .POST(body) verb. Here
// we use HttpBody::ofJson(...), which carries an application/json content-type,
// so the server sees a properly typed JSON payload.
//
// This example sends to a public echo endpoint (httpbin.org/post), so it needs
// outbound network access to succeed.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/HttpBody.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"

using com::srishticpp::http::HttpBody;
using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
// lang namespace: String, System, Throwable and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpclient::requests {

/// Runnable example: POST a JSON request body with a content-type header.
class PostJsonDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpClient client = HttpClient::newHttpClient();

      // ofJson() tags the body with the application/json media type; an explicit
      // header() call below shows you can also set/override headers by hand.
      const HttpBody body =
         HttpBody::ofJson("{\"name\":\"Srishti\",\"language\":\"C++\"}"_s);

      const HttpRequest request =
         HttpRequest::newBuilder(URI::create("https://httpbin.org/post"_s))
         .header("content-type"_s, "application/json"_s)
         .POST(body)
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

SRISHTI_MAIN(com::example::httpclient::requests::PostJsonDemo)
