// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A request slow enough for a graceful shutdown to overlap.
#include "com/example/httpserver/workers/SlowHandler.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {
void SlowHandler::handle(HttpExchange exchange) {
   Thread::sleep(1500_sl);
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write("slow work finished"_s.getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::workers
