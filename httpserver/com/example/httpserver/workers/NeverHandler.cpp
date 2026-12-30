// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The handler a server needs to build; no worker lives to call it.
#include "com/example/httpserver/workers/NeverHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {
void NeverHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.complete();
}
} // namespace com::example::httpserver::workers
