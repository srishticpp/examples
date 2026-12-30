// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Answers GET /status with a small JSON document.
#include "com/example/httpserver/routing/StatusHandler.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::routing {
void StatusHandler::handle(HttpExchange exchange) {
   JsonObject body = Json::object();

   body.put("service"_s, "srishti"_s)
   .put("status"_s, "ok"_s)
   .put("uptimeSeconds"_s, 42_si);

   const String json = body.toJson();

   exchange.response().status(200_si);
   exchange.response().header("content-type"_s,
                              "application/json; charset=utf-8"_s);
   exchange.response().write(json.getBytes(Charset::UTF_8));
   exchange.complete();
}
} // namespace com::example::httpserver::routing
