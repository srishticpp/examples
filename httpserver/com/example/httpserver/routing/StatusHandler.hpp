/*
 * Answers GET /status with a small JSON document.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Answers GET /status with a small JSON document.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_ROUTING_STATUSHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_ROUTING_STATUSHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::routing {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// Builds and returns a small JSON payload for GET /status.
class StatusHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::routing

#endif // COM_EXAMPLE_HTTPSERVER_ROUTING_STATUSHANDLER_HPP
