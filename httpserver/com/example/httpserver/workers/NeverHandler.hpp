/*
 * The handler a server needs to build; no worker lives to call it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// The handler a server needs to build; no worker lives to call it.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_NEVERHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_NEVERHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// Never reached: every worker exits before it can serve. A handler is still
/// required to build the server.
class NeverHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_NEVERHANDLER_HPP
