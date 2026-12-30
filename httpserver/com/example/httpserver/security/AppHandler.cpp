// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Greets the authenticated user, or anonymous.
#include "com/example/httpserver/security/AppHandler.hpp"

#include "com/srishticpp/http/server/HttpServerPrincipal.hpp"
#include "com/srishticpp/lang/String.hpp"

using com::srishticpp::http::server::HttpServerPrincipal;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::security {
void AppHandler::handle(HttpExchange exchange) {
   // On protected paths the authenticated user is available via principal().
   const HttpServerPrincipal principal = exchange.principal();
   const String who = principal.isNull() ? "anonymous"_s : principal.name();

   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(("hello, "_s + who).getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::security
