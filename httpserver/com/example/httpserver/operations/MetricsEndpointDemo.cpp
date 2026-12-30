// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: built-in /metrics endpoint (Prometheus + JSON).
//
// metricsEndpoint(options) exposes live server metrics over HTTP without writing a handler:
//
//   GET /metrics                 -> Prometheus text exposition (default)
//   GET /metrics?format=prometheus  (alias) -> Prometheus
//   GET /metrics?format=text        (alias) -> Prometheus
//   GET /metrics?format=json        -> JSON
//   GET /metrics?format=xml         -> 400 Bad Request
//
// Three metric groups are included and individually toggleable: HTTP server counters,
// process metrics (uptime/CPU/memory/threads), and system metrics (CPU count, memory).
// Access control: without an access-control rule the endpoint is served to loopback clients
// only (hidden 404 otherwise). To protect it beyond loopback, add a rule covering /metrics
// via .accessControl(...) -- see AccessControlDemo.cpp.
//
// The endpoint is answered before routing/filters but is subject to the concurrency limits.
// This sample binds an ephemeral port (port 0), reports it, then shuts down, so it is fully
// deterministic and offline.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerMetricsEndpointOptions.hpp"

#include "com/example/httpserver/operations/AppHandler.hpp"

using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::operations {

/// Serves request metrics from a built-in endpoint beside the application route.
class MetricsEndpointDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .metricsEndpoint(HttpServerMetricsEndpointOptions()
                          .path("/metrics"_s)   // GET /metrics -> Prometheus by default
                          .httpMetrics(true)    // HTTP counters (default)
                          .processMetrics(true) // uptime/cpu/memory/threads (default)
                          .systemMetrics(true)) // cpu count + physical memory (default)
         .handler(SafePointer<HttpHandler>(SafePointer<AppHandler>::create()))
         .build();

      server.start(); // returns immediately; a listener thread serves requests
      System::out.println("listening on port "_s + server.port());
      System::out.println("scrape: GET /metrics (loopback-only unless an accessControl rule covers it)"_s);
      System::out.println("formats: (default) prometheus | ?format=json | ?format=xml -> 400"_s);

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::operations

SRISHTI_MAIN(com::example::httpserver::operations::MetricsEndpointDemo)
