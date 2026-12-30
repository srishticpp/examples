/*
 * Minimal server handler that returns a JSON greeting.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_HELLOHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_HELLOHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"

namespace com::example::httpserver::minimal::handler {
/// @cond INTERNAL
using namespace com::srishticpp::http::server;
/// @endcond

/**
 * @brief Handles GET /api/hello with a JSON greeting carrying the current user count.
 *
 * The count is fetched through the service locator,
 * UserService::getInstance(), which shows a handler the container does not
 * manage reaching a container bean without injection. The application context
 * must therefore be installed as the process-wide default before the first
 * request arrives. The handler holds no state of its own.
 *
 * @par Usage
 * @code
 * HttpServerBuilder builder = HttpServer::newBuilder();
 * builder.get("/api/hello"_s, SafePointer<HttpHandler>(SafePointer<HelloHandler>::create()));
 * // GET /api/hello  ->  200 {"message":"Hello from Srishti","users":3}
 * @endcode
 *
 * @since SCPP1.0
 */
class HelloHandler final : public HttpHandler {
public:

   /**
    * @brief Answers status 200 with a greeting and the number of stored users.
    *
    * @param exchange the exchange to answer; it is completed
    *
    * @par Usage
    * @code
    * // GET /api/hello, with three users stored
    * // -> 200 application/json {"message":"Hello from Srishti","users":3}
    * @endcode
    */
   void handle(HttpExchange exchange) override;
};
}  // namespace com::example::httpserver::minimal::handler

#endif  // COM_EXAMPLE_HTTPSERVER_MINIMAL_HANDLER_HELLOHANDLER_HPP
