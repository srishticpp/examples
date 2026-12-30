// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/handler/HomeHandler.hpp"

#include "com/example/httpserver/minimal/ResponseWriter.hpp"

namespace com::example::httpserver::minimal::handler {

void HomeHandler::handle(HttpExchange exchange) {
   ResponseWriter::writeText(exchange, 200_si, "Srishti minimal server is running\n"_s);
}
}  // namespace com::example::httpserver::minimal::handler
