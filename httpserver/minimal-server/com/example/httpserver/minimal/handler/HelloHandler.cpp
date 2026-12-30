// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/httpserver/minimal/handler/HelloHandler.hpp"

#include "com/example/httpserver/minimal/ResponseWriter.hpp"
#include "com/example/httpserver/minimal/service/UserService.hpp"

namespace com::example::httpserver::minimal::handler {
using com::example::httpserver::minimal::service::UserService;

void HelloHandler::handle(HttpExchange exchange) {
   // Service locator in action: this handler is NOT container-managed and holds no
   // injected dependencies, yet it reaches the container's UserService through the
   // ContextBean mixin -- MinimalServer installed the context as the process-wide
   // default. Beans::get<UserService>() is the non-intrusive equivalent for classes
   // that do not carry the mixin.
   const sint users = UserService::getInstance().findAll().size();

   ResponseWriter::writeJson(
      exchange, 200_si,
      "{\"message\":\"Hello from Srishti\",\"users\":"_s + users + "}\n"_s);
}
}  // namespace com::example::httpserver::minimal::handler
