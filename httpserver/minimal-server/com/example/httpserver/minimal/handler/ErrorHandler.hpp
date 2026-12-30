/*
 * Minimal server handler that returns a demonstration HTTP 500.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_ERRORHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_ERRORHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"

namespace com::example::httpserver::minimal::handler {
/// @cond INTERNAL
using namespace com::srishticpp::http::server;
/// @endcond

/**
 * @brief Handles GET /api/error by deliberately answering HTTP 500.
 *
 * The response body is an ErrorResponse serialized by JsonMapper,
 * {"error":"demo error"}, which shows how the example shapes error payloads.
 * The handler holds no state, so one instance serves every request.
 *
 * @par Usage
 * @code
 * HttpServerBuilder builder = HttpServer::newBuilder();
 * builder.get("/api/error"_s, SafePointer<HttpHandler>(SafePointer<ErrorHandler>::create()));
 * // GET /api/error  ->  500 {"error":"demo error"}
 * @endcode
 *
 * @since SCPP1.0
 */
class ErrorHandler final : public HttpHandler {
public:

   /**
    * @brief Answers status 500 with the JSON body {"error":"demo error"}.
    *
    * @param exchange the exchange to answer; it is completed
    *
    * @par Usage
    * @code
    * // GET /api/error
    * // -> 500 application/json {"error":"demo error"}
    * @endcode
    */
   void handle(HttpExchange exchange) override;
};
}  // namespace com::example::httpserver::minimal::handler

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_ERRORHANDLER_HPP
