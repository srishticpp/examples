// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Reports the resolved client address and the raw transport peer.
#include "com/example/httpserver/security/WhoAmIHandler.hpp"

#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::security {
void WhoAmIHandler::handle(HttpExchange exchange) {
   const auto   client = exchange.clientAddress();  // resolved originating client
   const auto   peer   = exchange.remoteAddress();  // raw transport peer (proxy behind an LB)
   const String body   = String::format(
      "client={}\nforwarded={}\npeer={}\n"_s,
      (client.isNull() ? "unknown"_s : client.getHostAddress()),
      exchange.isForwardedClientAddress(),
      (peer.isNull() ? "unknown"_s : peer.getAddress().getHostAddress()));

   exchange.response().status(200_si);
   exchange.response().header("content-type"_s, "text/plain"_s);
   exchange.response().write(body.getBytes());
   exchange.complete();
}
} // namespace com::example::httpserver::security
