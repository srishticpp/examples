// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: enabling CORS with a built-in filter.
//
// A filter wraps every request/response so cross-cutting concerns live outside
// your handlers. HttpCorsFilter adds the Access-Control-* headers that let
// browsers on other origins call your API. Attach it with builder.filter(...)
// and configure which origins/methods are allowed. This sample starts the
// server, then calls it back over loopback with an Origin header and prints the
// CORS response header the filter added -- a full round-trip, offline.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/HttpMethod.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/server/HttpCorsFilter.hpp"
#include "com/srishticpp/http/server/HttpFilter.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"

#include "com/example/httpserver/filters/DataHandler.hpp"

using com::srishticpp::http::HttpMethod;
using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::filters {

/// Calls back its own server to show the CORS filter answering preflight and simple requests.
class CorsFilterDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Allow GET from one origin; the filter turns this into the right headers.
      SafePointer<HttpCorsFilter> cors = SafePointer<HttpCorsFilter>::create();

      cors->allowedOrigins(Array<String>::of("https://app.example.com"_s))
      .allowedMethods(Array<HttpMethod>::of(HttpMethod::GET()));

      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .filter(SafePointer<HttpFilter>(cors))
         .get("/data"_s,
              SafePointer<HttpHandler>(SafePointer<DataHandler>::create()))
         .build();
      server.start();
      const sint port = server.port();
      System::out.println("server on port "_s + port);

      // Call it back as if from a browser on app.example.com.
      const HttpClient  client  = HttpClient::newHttpClient();
      const HttpRequest request =
         HttpRequest::newBuilder(
            URI::create("http://127.0.0.1:"_s + port + "/data"_s))
         .header("origin"_s, "https://app.example.com"_s)
         .GET()
         .build();
      const HttpResponse response = client.send(request);

      System::out.println("status = "_s + response.statusCode());
      System::out.println("access-control-allow-origin = "_s +
                          response.headers().get("access-control-allow-origin"_s));

      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::filters

SRISHTI_MAIN(com::example::httpserver::filters::CorsFilterDemo)
