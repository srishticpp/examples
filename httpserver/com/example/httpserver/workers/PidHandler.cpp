// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Answers GET /pid with the process id of the worker that handled it.
#include "com/example/httpserver/workers/PidHandler.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {
void PidHandler::handle(HttpExchange exchange) {
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(
      System::getProperty("process.id"_s).getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::workers
