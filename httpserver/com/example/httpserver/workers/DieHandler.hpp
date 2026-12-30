/*
 * Terminates the worker that handles GET /die abnormally.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Terminates the worker that handles GET /die abnormally.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_DIEHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_DIEHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// GET /die makes the worker log its dying words to stderr (they surface in
/// the supervisor's crash report as the stderr tail) and terminate abnormally
/// -- a stand-in for any fatal failure that takes a worker process down.
class DieHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_DIEHANDLER_HPP
