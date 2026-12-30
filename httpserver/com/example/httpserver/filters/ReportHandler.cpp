// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A large, repetitive text report that compresses well.
#include "com/example/httpserver/filters/ReportHandler.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::filters {
void ReportHandler::handle(HttpExchange exchange) {
   StringBuilder builder;

   for (sint i = 0_si; i < 200_si; ++i) {
      builder.append("the quick brown fox jumps over the lazy dog\n"_s);
   }
   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(builder.toString().getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::filters
