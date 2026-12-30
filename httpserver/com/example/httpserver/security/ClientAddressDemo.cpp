// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: resolving the originating client address behind trusted proxies.
//
// Out of the box, HttpExchange::clientAddress() is simply the transport peer -- the same
// address remoteAddress() reports. Behind a reverse proxy or load balancer that peer is the
// proxy itself, and the real client travels in a forwarded header. forwardedHeaders(options)
// names the proxies the server trusts (CIDR blocks) and the forwarded headers to consult:
//
//   .forwardedHeaders(ForwardedHeadersOptions()
//       .trustedProxyCidrs(...)        // who may speak for clients ("10.0.0.0/8", "::1/128")
//       .useXForwardedFor(true))       // convenience for headers({"X-Forwarded-For"})
//
// Resolution is rightmost-untrusted: only when the transport peer is a trusted proxy is the
// header consulted; entries are walked right to left skipping trusted hops; the first
// non-trusted entry is the client; malformed entries fall back to the raw peer. Forwarded
// headers from untrusted peers are spoofable noise and are never consulted. Several headers
// can be listed in priority order (first present wins) for Cloudflare/Nginx style setups:
//
//   .headers(Array<String>::of("CF-Connecting-IP"_s, "X-Forwarded-For"_s, "X-Real-IP"_s))
//
// The resolved identity is what the server's protection features (abuseProtection) key on.
// remoteAddress() always stays the raw transport peer. This sample binds an ephemeral port,
// reports it, then shuts down, so it is fully deterministic and offline.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/ForwardedHeadersOptions.hpp"
#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"

#include "com/example/httpserver/security/WhoAmIHandler.hpp"

using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::security {

/// Shows how the originating client address is resolved behind a proxy.
class ClientAddressDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         // Trust loopback (this demo) and the RFC1918 range a real LB would live in. A bad
         // CIDR throws right here (eager validation), not somewhere in traffic behavior.
         .forwardedHeaders(ForwardedHeadersOptions()
                           .trustedProxyCidrs(Array<String>::of("127.0.0.0/8"_s, "::1/128"_s,
                                                                "10.0.0.0/8"_s))
                           .useXForwardedFor(true))
         .handler(SafePointer<HttpHandler>(SafePointer<WhoAmIHandler>::create()))
         .build();

      server.start();
      System::out.println("listening on port "_s + server.port());
      System::out.println("try:   curl http://127.0.0.1:<port>/            (client == peer)"_s);
      System::out.println("then:  curl -H 'X-Forwarded-For: 203.0.113.7' http://127.0.0.1:<port>/"_s);
      System::out.println("       -> client=203.0.113.7 forwarded=true, peer stays loopback"_s);

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::security

SRISHTI_MAIN(com::example::httpserver::security::ClientAddressDemo)
