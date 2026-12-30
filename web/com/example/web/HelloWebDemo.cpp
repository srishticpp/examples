// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Web: register a typed controller route over the production server.
#include "com/example/web/HelloController.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/web/application/WebApplication.hpp"
#include "com/srishticpp/web/routing/RouteRegistry.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::http::server::HttpServer;
using namespace com::srishticpp::web;
using namespace com::srishticpp::web::application;
using namespace com::srishticpp::web::routing;

namespace com::example::web {

/// Routes GET /hello/{name} to HelloController, starts on an ephemeral port and stops.
class HelloWebDemo {
public:
   static void main(sunused const Array<String>& args) {
      RouteRegistry routes;

      routes.get(
         "/hello/{name}"_s,
         SafePointer<HelloController>::create(),
         &HelloController::hello);

      WebApplication application =
         WebApplication::builder()
         .server(HttpServer::newBuilder().port(0_si))
         .routes(routes)
         .build();

      application.start();
      System::out.println(
         "Web application listening on port "_s + application.port());
      application.stop();
   }
};
} // namespace com::example::web

SRISHTI_MAIN(com::example::web::HelloWebDemo)
