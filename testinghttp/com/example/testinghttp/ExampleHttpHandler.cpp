/*
 * Fixed-response HTTP handler exercised by the HTTP testing example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testinghttp/ExampleHttpHandler.hpp"

#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::testinghttp {

using namespace com::srishticpp::lang;

void ExampleHttpHandler::handle(HttpExchange exchange) {
   exchange.response().status(201_si);
   exchange.response().header("Content-Type"_s, "application/json"_s);
   exchange.response().addHeader("X-Example"_s, "testing"_s);
   exchange.response().addHeader(
      "Set-Cookie"_s,
      "session=example; Path=/; HttpOnly"_s);
   exchange.response().write(
      "{\"created\":true,\"items\":[1,2]}"_s.getBytes(Charset::UTF_8));
   exchange.complete();
}
} // namespace com::example::testinghttp
