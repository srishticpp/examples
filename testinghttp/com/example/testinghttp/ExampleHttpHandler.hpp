/*
 * Fixed-response HTTP handler exercised by the HTTP testing example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_TESTINGHTTP_EXAMPLEHTTPHANDLER_HPP
#define COM_EXAMPLE_TESTINGHTTP_EXAMPLEHTTPHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"

namespace com::example::testinghttp {

/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
/// @endcond

/**
 * @brief The production handler the HTTP testing example puts under test.
 *
 * Every exchange it handles answers 201 with a JSON body
 * {"created":true,"items":[1,2]}, a Content-Type of application/json, an
 * X-Example header and a session cookie, whatever the request carried. It
 * holds no state and is safe to share between threads.
 *
 * @par Usage
 * @code
 * HttpServerBuilder builder;
 * builder.post("/items"_s, SafePointer<HttpHandler>(SafePointer<ExampleHttpHandler>::create()));
 * @endcode
 *
 * @since SCPP1.0
 */
class ExampleHttpHandler final : public HttpHandler {
public:

   /**
    * @brief Writes the fixed 201 response and completes the exchange.
    *
    * @param exchange the exchange to answer
    */
   void handle(HttpExchange exchange) override;
};
} // namespace com::example::testinghttp

#endif // COM_EXAMPLE_TESTINGHTTP_EXAMPLEHTTPHANDLER_HPP
