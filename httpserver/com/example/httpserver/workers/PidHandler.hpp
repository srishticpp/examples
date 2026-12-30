/*
 * Answers GET /pid with the process id of the worker that handled it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Answers GET /pid with the process id of the worker that handled it.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_PIDHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_PIDHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// GET /pid answers with the handling worker's process id, so we can watch
/// requests land on live workers and see a fresh pid after a crash.
class PidHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_PIDHANDLER_HPP
