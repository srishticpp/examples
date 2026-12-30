// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: per-URL-pattern concurrency limits.
//
// On top of the per-listener workers().maxConcurrentRequests() ceiling, two builder settings
// give finer control over how many requests may run at once:
//
//   * alwaysAllowedRequestPatterns({...}) -- paths matching any of these glob
//     patterns are NEVER blocked. They bypass both the global ceiling and every
//     per-pattern limit (and never consume global headroom), so health checks and
//     liveness probes keep answering even while the server is saturated.
//
//   * concurrentRequestLimitPatterns({{pattern, limit}, ...}) -- each pattern gets
//     its own concurrent-request ceiling. A matching request must pass BOTH the
//     global limit AND its pattern's sub-limit (stacked); the first configured
//     pattern that matches wins. Exceeding either limit sheds the request with
//     503 Service Unavailable before the handler runs.
//
// Patterns are glob-style over path segments: a literal segment matches exactly
// (/metrics), '*' matches one segment (/api/*/list), and '**' matches zero or more
// trailing segments (/health/** matches /health, /health/live, /health/live/deep).
//
// This sample binds an ephemeral port (port 0), reports it, then shuts down, so it
// is fully deterministic and offline.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Pair.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerHttpOptions.hpp"
#include "com/srishticpp/http/server/HttpServerWorkerOptions.hpp"

#include "com/example/httpserver/operations/EchoHandler.hpp"

using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer, Array, Pair and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::operations {

/// Shows the ways a server bounds how many requests run at once.
class ConcurrencyLimitPatternsDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<HttpHandler> handler(SafePointer<EchoHandler>::create());

      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         // At most 10 requests run concurrently per worker process (per-listener limit)...
         .http(HttpServerHttpOptions().workers(
                  HttpServerWorkerOptions().maxConcurrentRequests(10_si)))
         // Built-in liveness probe: GET/HEAD /ping is answered 200 "OK" automatically,
         // before routing/filters, and bypasses the concurrency limits below (so a load
         // balancer keeps getting a liveness signal even when the server is saturated).
         .enablePing()
         // ...and these app paths are never blocked either (health/metrics scrapers).
         .alwaysAllowedRequestPatterns(
            Array<String>::of("/health/**"_s, "/metrics"_s))
         // ...and these, which are throttled below the global ceiling: reports to
         // 5 concurrent, exports to 2, admin to 1. First configured match wins.
         .concurrentRequestLimitPatterns(Array<Pair<String, sint> >::of(
                                            Pair<String, sint>("/api/reports/**"_s, 5_si),
                                            Pair<String, sint>("/api/export/**"_s, 2_si),
                                            Pair<String, sint>("/admin/**"_s, 1_si)))
         .handler(handler)
         .build();

      server.start(); // returns immediately; a listener thread serves requests
      System::out.println("listening on port "_s + server.port());
      System::out.println("global concurrent-request limit = 10"_s);
      System::out.println("built-in liveness: GET/HEAD /ping -> 200 OK (bypasses limits)"_s);
      System::out.println("always allowed (unlimited): /health/**, /metrics"_s);
      System::out.println("throttled: /api/reports/** -> 5, /api/export/** -> 2, /admin/** -> 1"_s);

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::operations

SRISHTI_MAIN(com::example::httpserver::operations::ConcurrencyLimitPatternsDemo)
