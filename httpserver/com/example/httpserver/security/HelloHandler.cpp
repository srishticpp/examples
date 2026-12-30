// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The route AbuseProtectionDemo rate-limits.
#include "com/example/httpserver/security/HelloHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::security {
void HelloHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write("hello"_s.getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::security
