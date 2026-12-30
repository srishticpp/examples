// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/handler/EchoHandler.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

#include "com/example/httpserver/minimal/ResponseWriter.hpp"

namespace com::example::httpserver::minimal::handler {

void EchoHandler::handle(HttpExchange exchange) {
   // request().body() returns the buffered request bytes; String(bytes) decodes
   // them as UTF-8. How much is buffered is bounded by limits.maxRequestBodyBytes
   // in server.json (2mb in the dev overlay).
   const Array<subyte> bytes = exchange.request().body();
   const String        body  = String(bytes);

   ResponseWriter::writeJson(exchange, 200_si, "{\"echo\":\""_s + ResponseWriter::jsonEscape(body) + "\"}\n"_s);
}
}  // namespace com::example::httpserver::minimal::handler
