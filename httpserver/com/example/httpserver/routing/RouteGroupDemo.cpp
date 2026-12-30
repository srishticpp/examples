// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: grouping routes under a shared prefix.
//
// A route group collects related routes under a common path prefix (and can
// carry its own filters), so you register "/users" and "/health" once under
// "/api" instead of repeating the prefix on every route. builder.routeGroup()
// returns a group you add routes to; they share the builder's backing. This
// sample registers two grouped routes, then calls both over loopback -- offline.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpRouteGroup.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerBuilder.hpp"
#include "com/example/httpserver/routing/TextHandler.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::routing {

/// Registers routes under a shared prefix and calls them back.
class RouteGroupDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServerBuilder builder = HttpServer::newBuilder();

      builder.port(0_si).accessLog();

      // Everything registered on the group lives under the "/api" prefix.
      HttpRouteGroup api = builder.routeGroup("/api"_s);
      api.get("/users"_s,
              SafePointer<HttpHandler>(SafePointer<TextHandler>::create("[\"ada\",\"alan\"]"_s)))
      .get("/health"_s,
           SafePointer<HttpHandler>(SafePointer<TextHandler>::create("ok"_s)));

      HttpServer server = builder.build();
      server.start();
      const sint port = server.port();
      System::out.println("server on port "_s + port);

      const HttpClient   client = HttpClient::newHttpClient();
      const String       base   = "http://127.0.0.1:"_s + port;
      const HttpResponse users  =
         client.send(HttpRequest::newBuilder(URI::create(base + "/api/users"_s)).GET().build());
      const HttpResponse health =
         client.send(HttpRequest::newBuilder(URI::create(base + "/api/health"_s)).GET().build());

      System::out.formatln("GET /api/users  -> {} {}"_s, users.statusCode(), users.bodyAsString());
      System::out.formatln("GET /api/health -> {} {}"_s, health.statusCode(), health.bodyAsString());

      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::routing

SRISHTI_MAIN(com::example::httpserver::routing::RouteGroupDemo)
