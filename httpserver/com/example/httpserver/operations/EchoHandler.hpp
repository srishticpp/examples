/*
 * Echoes the request path, so each limited route can be told apart.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Echoes the request path, so each limited route can be told apart.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_OPERATIONS_ECHOHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_OPERATIONS_ECHOHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::operations {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// One handler serves every route in this sample; it just echoes the request path.
class EchoHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::operations

#endif // COM_EXAMPLE_HTTPSERVER_OPERATIONS_ECHOHANDLER_HPP
