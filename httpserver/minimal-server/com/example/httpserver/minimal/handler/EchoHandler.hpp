/*
 * Minimal server handler that echoes the request body as JSON.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_ECHOHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_ECHOHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"

namespace com::example::httpserver::minimal::handler {
/// @cond INTERNAL
using namespace com::srishticpp::http::server;
/// @endcond

/**
 * @brief Handles POST /api/echo by echoing the request body inside a JSON envelope.
 *
 * The buffered request body is decoded as UTF-8, escaped with
 * ResponseWriter::jsonEscape(), and returned as {"echo":"...body..."} with
 * status 200. How much body is buffered is bounded by
 * limits.maxRequestBodyBytes in server.json. The handler holds no state, so one
 * instance serves every request concurrently.
 *
 * @par Usage
 * @code
 * HttpServerBuilder builder = HttpServer::newBuilder();
 * builder.post("/api/echo"_s, SafePointer<HttpHandler>(SafePointer<EchoHandler>::create()));
 * // POST /api/echo with the body hi  ->  200 {"echo":"hi"}
 * @endcode
 *
 * @since SCPP1.0
 */
class EchoHandler final : public HttpHandler {
public:

   /**
    * @brief Echoes the request body back as {"echo":"..."} with status 200.
    *
    * @param exchange the exchange whose request body is echoed; it is completed
    *
    * @par Usage
    * @code
    * // POST /api/echo with the body hi
    * // -> 200 application/json {"echo":"hi"}
    * @endcode
    */
   void handle(HttpExchange exchange) override;
};
}  // namespace com::example::httpserver::minimal::handler

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_ECHOHANDLER_HPP
