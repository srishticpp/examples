// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/handler/ErrorHandler.hpp"

#include "com/srishticpp/json/JsonMapper.hpp"

#include "com/example/httpserver/minimal/ResponseWriter.hpp"
#include "com/example/httpserver/minimal/response/ErrorResponse.hpp"

namespace com::example::httpserver::minimal::handler {

using com::srishticpp::json::JsonMapper;
using com::example::httpserver::minimal::response::ErrorResponse;

void ErrorHandler::handle(HttpExchange exchange) {
   ErrorResponse error;

   error.setError("demo error"_s);
   ResponseWriter::writeJson(exchange, 500_si, JsonMapper::toJson(error) + "\n"_s);
}
}  // namespace com::example::httpserver::minimal::handler
