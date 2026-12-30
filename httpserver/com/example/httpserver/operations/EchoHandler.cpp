// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Echoes the request path, so each limited route can be told apart.
#include "com/example/httpserver/operations/EchoHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::operations {
void EchoHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(("handled "_s + exchange.request().uri().getRawPath()).getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::operations
