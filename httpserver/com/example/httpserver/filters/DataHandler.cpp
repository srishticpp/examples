// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The cross-origin resource CorsFilterDemo protects.
#include "com/example/httpserver/filters/DataHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::filters {
void DataHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write("ok"_s.getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::filters
