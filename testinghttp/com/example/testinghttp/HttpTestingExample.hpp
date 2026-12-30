/*
 * In-process and live HTTP testing examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_TESTINGHTTP_HTTPTESTINGEXAMPLE_HPP
#define COM_EXAMPLE_TESTINGHTTP_HTTPTESTINGEXAMPLE_HPP

#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServerBuilder.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/testing/http/TestHttpRequest.hpp"
#include "com/srishticpp/testing/http/TestHttpResponse.hpp"

namespace com::example::testinghttp {
/// @cond INTERNAL
using namespace com::srishticpp::testing::http;
using com::srishticpp::http::client::HttpResponse;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::http::server::HttpServerBuilder;
using com::srishticpp::lang::SafePointer;
/// @endcond

/**
 * @brief Exercises production HTTP handlers through Srishti test clients.
 * @since SCPP1.0
 *
 * @details The in-process path reuses the production server pipeline without a
 * socket. The live path uses the production HTTP client and an ephemeral
 * loopback server.
 *
 * @par Usage
 * @code
 * const TestHttpResponse response =
 *    HttpTestingExample::performInProcess(HttpTestingExample::request());
 * HttpAssertions::assertStatus(201_si, response);
 * @endcode
 */
class HttpTestingExample final {
public:

   /**
    * @brief Creates a POST request containing headers, query, cookies, and JSON.
    * @return A detached test request.
    *
    * @par Usage
    * @code
    * const TestHttpRequest request = HttpTestingExample::request();
    * request.getTarget();   // "/items?view=full+view"
    * request.hasBody();     // true
    * @endcode
    */
   static TestHttpRequest request();

   /**
    * @brief Performs a request without opening a socket.
    * @param request Request passed through the production server pipeline.
    * @return Captured response.
    *
    * @par Usage
    * @code
    * const TestHttpResponse response =
    *    HttpTestingExample::performInProcess(HttpTestingExample::request());
    * HttpAssertions::assertStatus(201_si, response);
    * @endcode
    */
   static TestHttpResponse performInProcess(const TestHttpRequest& request);

   /**
    * @brief Performs a request through an ephemeral loopback server.
    * @param request Request sent with the production HTTP client.
    * @return Captured response.
    *
    * @par Usage
    * @code
    * const HttpResponse response =
    *    HttpTestingExample::performLive(HttpTestingExample::request());
    * HttpAssertions::assertStatus(201_si, response);
    * @endcode
    */
   static HttpResponse performLive(const TestHttpRequest& request);

private:
   HttpTestingExample() = delete;

   /// Returns a fresh ExampleHttpHandler as the handler type the router takes.
   static SafePointer<HttpHandler> exampleHandler();

   /// Builds the application under test: POST /items routed to ExampleHttpHandler.
   static HttpServerBuilder application();
};
} // namespace com::example::testinghttp

#endif // COM_EXAMPLE_TESTINGHTTP_HTTPTESTINGEXAMPLE_HPP
