/*
 * The application route ConfigEndpointDemo serves beside its config endpoint.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// The application route ConfigEndpointDemo serves beside its config endpoint.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_CONFIGURATION_APPHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_CONFIGURATION_APPHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::configuration {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// The application route ConfigEndpointDemo serves beside its config endpoint.
class AppHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::configuration

#endif // COM_EXAMPLE_HTTPSERVER_CONFIGURATION_APPHANDLER_HPP
