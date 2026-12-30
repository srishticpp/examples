/*
 * Reports the resolved client address and the raw transport peer.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Reports the resolved client address and the raw transport peer.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_SECURITY_WHOAMIHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_SECURITY_WHOAMIHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"

namespace com::example::httpserver::security {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
/// @endcond

/// Echoes who the server thinks is calling: the resolved client, whether a trusted forwarded
/// header supplied it, and the raw transport peer.
class WhoAmIHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Answers one request routed to this handler.
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::httpserver::security

#endif // COM_EXAMPLE_HTTPSERVER_SECURITY_WHOAMIHANDLER_HPP
