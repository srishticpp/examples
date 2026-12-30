/*
 * Kills the worker that handles GET /crash.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Kills the worker that handles GET /crash.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_CRASHHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_CRASHHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// GET /crash kills the worker process -- its stderr line becomes the crash
/// report's tail. A stand-in for any hard crash (segfault, assertion, OOM
/// kill); only this one worker dies.
class CrashHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_CRASHHANDLER_HPP
