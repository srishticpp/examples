/*
 * The cross-origin resource CorsFilterDemo protects.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// The cross-origin resource CorsFilterDemo protects.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_FILTERS_DATAHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_FILTERS_DATAHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::filters {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// The cross-origin resource CorsFilterDemo protects.
class DataHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::filters

#endif // COM_EXAMPLE_HTTPSERVER_FILTERS_DATAHANDLER_HPP
