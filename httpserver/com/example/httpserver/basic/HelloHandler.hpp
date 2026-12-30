/*
 * The handler HelloDemo routes GET /hello to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// The handler HelloDemo routes GET /hello to.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_BASIC_HELLOHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_BASIC_HELLOHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::basic {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// A handler answers one route: subclass HttpHandler and override handle().
class HelloHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::basic

#endif // COM_EXAMPLE_HTTPSERVER_BASIC_HELLOHANDLER_HPP
