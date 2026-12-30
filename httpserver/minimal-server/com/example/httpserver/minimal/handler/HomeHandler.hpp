/*
 * Minimal server handler for the plain-text landing page.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_HOMEHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_HOMEHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"

namespace com::example::httpserver::minimal::handler {
/// @cond INTERNAL
using namespace com::srishticpp::http::server;
/// @endcond

/**
 * @brief Handles GET / with a plain-text landing page.
 *
 * HttpHandler already derives from DefaultObject, so a handler only overrides
 * handle() and need not inherit DefaultObject itself. The handler holds no
 * state, so one instance serves every request.
 *
 * @par Usage
 * @code
 * HttpServerBuilder builder = HttpServer::newBuilder();
 * builder.get("/"_s, SafePointer<HttpHandler>(SafePointer<HomeHandler>::create()));
 * // GET /  ->  200 "Srishti minimal server is running"
 * @endcode
 *
 * @since SCPP1.0
 */
class HomeHandler final : public HttpHandler {
public:

   /**
    * @brief Answers status 200 with the text "Srishti minimal server is running".
    *
    * @param exchange the exchange to answer; it is completed
    *
    * @par Usage
    * @code
    * // GET /
    * // -> 200 text/plain "Srishti minimal server is running"
    * @endcode
    */
   void handle(HttpExchange exchange) override;
};
}  // namespace com::example::httpserver::minimal::handler

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_HOMEHANDLER_HPP
