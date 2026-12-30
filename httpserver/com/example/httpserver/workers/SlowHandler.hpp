/*
 * A request slow enough for a graceful shutdown to overlap.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// A request slow enough for a graceful shutdown to overlap.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_SLOWHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_SLOWHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// GET /slow: a request that takes 1.5s -- long enough that the demo's
/// graceful shutdown overlaps it and has to wait for it.
class SlowHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_SLOWHANDLER_HPP
