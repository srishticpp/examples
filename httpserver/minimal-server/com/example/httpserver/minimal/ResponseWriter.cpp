// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/ResponseWriter.hpp"

namespace com::example::httpserver::minimal {

void ResponseWriter::writeText(HttpExchange exchange, sint status, const String& body) {
   exchange.response().status(status);
   exchange.response().header("content-type"_s, "text/plain; charset=utf-8"_s);
   exchange.response().write(body.getBytes());
   exchange.complete();
}

void ResponseWriter::writeJson(HttpExchange exchange, sint status, const String& json) {
   exchange.response().status(status);
   exchange.response().header("content-type"_s,
                              "application/json; charset=utf-8"_s);
   exchange.response().write(json.getBytes());
   exchange.complete();
}

String ResponseWriter::jsonEscape(const String& raw) {
   return(raw.replace("\\"_s, "\\\\"_s)
          .replace("\""_s, "\\\""_s)
          .replace("\n"_s, "\\n"_s)
          .replace("\r"_s, "\\r"_s)
          .replace("\t"_s, "\\t"_s));
}
}  // namespace com::example::httpserver::minimal
