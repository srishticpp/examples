// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: generic abuse protection with AbuseProtectionOptions.
//
// Server-level protection keyed by the resolved client IP -- strictly transport/request-level
// signals (request rate, concurrent connections, protocol violations, 404-scanning bursts),
// never API keys, users, or business rules (those belong in the application):
//
//   AbuseProtectionOptions::publicEdge()   // internet-edge tuning, starts in OBSERVE mode:
//                                          //   600 req/min per client (burst 120 per 10 s)
//                                          //   64 concurrent connections per client
//                                          //   block 5 min after 10 violation points/min
//
// Recommended rollout: ship publicEdge() as-is first. Observe mode admits everything and
// counts what WOULD have been rejected -- watch srishti_http_abuse_observed_total (and the
// JSON metrics' top-offenders report) on the /metrics endpoint, then flip to
// .mode(AbuseMode::Enforce) once the numbers look right for real traffic. When enforcing:
// rate overruns answer 429 + Retry-After; violating clients are blocked temporarily (403 on
// open connections, new connections silently refused); the built-in /ping and always-allow
// patterns bypass abuse checks so health probes never fail from a shared NAT's abuse score.
//
// Behind a proxy or load balancer, configure forwardedHeaders(...) as well -- without it every
// request appears to come from the proxy's address (and trusted proxies are exempt from all
// abuse enforcement). This sample binds an ephemeral port, reports it, then shuts down.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/AbuseMode.hpp"
#include "com/srishticpp/http/server/AbuseProtectionOptions.hpp"
#include "com/srishticpp/http/server/ForwardedHeadersOptions.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerMetricsEndpointOptions.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/example/httpserver/security/HelloHandler.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::security {

/// Shows the rate limits and request bounds that protect a server from abuse.
class AbuseProtectionDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         // Behind an LB, resolve the real client first: abuse protection keys on it.
         .forwardedHeaders(ForwardedHeadersOptions()
                           .trustedProxyCidrs(Array<String>::of("10.0.0.0/8"_s))
                           .useXForwardedFor(true))
         // Internet-edge tuning. Remove .mode(...) to run the safe Observe rollout; the
         // remaining overrides show the fluent preset-then-adjust style.
         .abuseProtection(AbuseProtectionOptions::publicEdge()
                          .mode(AbuseMode::Enforce)
                          .temporaryBlock(Duration::ofMinutes(5_sl))
                          .maxRequestsPerMinute(300_si)                 // tighter than the preset
                          .exemptCidrs(Array<String>::of("192.0.2.0/24"_s)))         // health checkers
         .enablePing()         // liveness probes bypass abuse checks entirely
         .metricsEndpoint(HttpServerMetricsEndpointOptions())      // srishti_http_abuse_* + JSON top-offenders
         .handler(SafePointer<HttpHandler>(SafePointer<HelloHandler>::create()))
         .build();

      server.start();
      System::out.println("listening on port "_s + server.port());
      System::out.println("burst > 50 req/10s from one IP  -> 429 with Retry-After"_s);
      System::out.println("repeated 404 scanning           -> temporary 403 block (5 min)"_s);
      System::out.println("watch: GET /metrics             -> srishti_http_abuse_*_total"_s);
      System::out.println("       GET /metrics?format=json -> \"abuse\": { ..., topOffenders }"_s);

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::security

SRISHTI_MAIN(com::example::httpserver::security::AbuseProtectionDemo)
