/*
 * A large, repetitive text report that compresses well.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// A large, repetitive text report that compresses well.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_FILTERS_REPORTHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_FILTERS_REPORTHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::filters {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// Returns a highly compressible body (the same line repeated many times).
class ReportHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::filters

#endif // COM_EXAMPLE_HTTPSERVER_FILTERS_REPORTHANDLER_HPP
