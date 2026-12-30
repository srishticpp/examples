/*
 * In-process and live HTTP testing example implementation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/testinghttp/HttpTestingExample.hpp"

#include "com/example/testinghttp/ExampleHttpHandler.hpp"

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/testing/http/HttpTestClient.hpp"
#include "com/srishticpp/testing/http/LiveHttpServer.hpp"
#include "com/srishticpp/testing/http/LiveHttpTestClient.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::http::server;

namespace com::example::testinghttp {

TestHttpRequest HttpTestingExample::request() {
   return(
      TestHttpRequest::post("/items"_s)
      .header("Accept"_s, "text/plain"_s)
      .header("Accept"_s, "application/json"_s)
      .addHeader("X-Trace"_s, "first"_s)
      .addHeader("X-Trace"_s, "second"_s)
      .queryParameter("view"_s, "full view"_s)
      .cookie("session"_s, "example"_s)
      .body("{\"name\":\"sample\"}"_s, "application/json"_s));
}

TestHttpResponse HttpTestingExample::performInProcess(
   const TestHttpRequest& request) {
   return(HttpTestClient::bindTo(application()).perform(request));
}

HttpResponse HttpTestingExample::performLive(
   const TestHttpRequest& request) {
   const LiveHttpServer     server = LiveHttpServer::start(application());
   const LiveHttpTestClient client = LiveHttpTestClient::connectTo(server);

   return(client.perform(request));
}

SafePointer<HttpHandler> HttpTestingExample::exampleHandler() {
   return(SafePointer<HttpHandler>(
             SafePointer<ExampleHttpHandler>::create()));
}

HttpServerBuilder HttpTestingExample::application() {
   HttpServerBuilder builder;

   builder.post("/items"_s, exampleHandler());
   return(builder);
}
} // namespace com::example::testinghttp
