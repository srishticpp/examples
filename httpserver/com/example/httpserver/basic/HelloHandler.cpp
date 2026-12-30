// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The handler HelloDemo routes GET /hello to.
#include "com/example/httpserver/basic/HelloHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::basic {
void HelloHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write("Hello from Srishti!"_s.getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::basic
