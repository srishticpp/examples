/*
 * Forwarding to an application, load balanced across two instances.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/FixedResponse.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/health/HealthCheck.hpp"
#include "com/srishticpp/http/gateway/loadbalancer/LoadBalancingPolicy.hpp"
#include "com/srishticpp/http/gateway/proxy/ProxyRetryPolicy.hpp"
#include "com/srishticpp/http/gateway/proxy/ProxyTimeoutPolicy.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRoute.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRouteBuilder.hpp"
#include "com/srishticpp/http/gateway/upstream/Upstream.hpp"
#include "com/srishticpp/http/gateway/upstream/UpstreamBuilder.hpp"
#include "com/srishticpp/http/gateway/upstream/UpstreamTarget.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::http::gateway::health;
using namespace com::srishticpp::http::gateway::loadbalancer;
using namespace com::srishticpp::http::gateway::proxy;
using namespace com::srishticpp::http::gateway::route;
using namespace com::srishticpp::http::gateway::upstream;
using namespace com::srishticpp::lang;
using com::srishticpp::time::Duration;

namespace com::example::httpgateway::proxy {

/// Runnable example: Forwarding to an application, load balanced across two instances.
class ReverseProxyDemo {
public:
   static void main(sunused const Array<String>& args) {
      // An upstream names a service, not an address, so a route survives the
      // instances behind it being replaced, moved, or scaled.
      const Upstream application = Upstream::newBuilder()
                                   .name("tools-app"_s)
                                   .target(UpstreamTarget::of("tools-1"_s, "127.0.0.1"_s, 8101_si))
                                   .target(UpstreamTarget::of("tools-2"_s, "127.0.0.1"_s, 8102_si)
                                           // Never more than 32 requests in flight
                                           // to this instance at once.
                                           .withMaxActiveRequests(32_si))
                                   .loadBalancing(LoadBalancingPolicy::LEAST_CONNECTIONS)
                                   // Probing withdraws an instance that stops
                                   // answering, between requests rather than
                                   // after one fails.
                                   .healthCheck(HealthCheck::of("/healthz"_s)
                                                .withInterval(Duration::ofSeconds(5_sl))
                                                .withTimeout(Duration::ofSeconds(2_sl)))
                                   .build();
      HttpGatewayBuilder builder;

      builder.bindAddress("127.0.0.1"_s)
      .port(8080_si)
      .defaultResponse(FixedResponse::of(404_si))
      .upstream(application)
      .proxyTimeouts(ProxyTimeoutPolicy()
                     .withConnectTimeout(Duration::ofSeconds(2_sl))
                     .withResponseTimeout(Duration::ofSeconds(30_sl)))
      // A retry goes to a DIFFERENT instance, never the same one, and only when
      // nothing has been sent to the client yet.
      .proxyRetries(ProxyRetryPolicy().withMaxAttempts(2_si))
      .route(GatewayRoute::newBuilder()
             .path("/api"_s)
             // The application sees /api/... unchanged; pass true to strip it.
             .proxy("tools-app"_s)
             .build());
      HttpGateway gateway = builder.build();

      gateway.start();
      System::out.println("listening on http://127.0.0.1:"_s + String::valueOf(gateway.port()));
      System::out.println("Start something on 127.0.0.1:8101 and 127.0.0.1:8102, then:"_s);
      System::out.println("  curl http://127.0.0.1:8080/api/anything"_s);
      System::out.println("With neither running, the gateway answers 502 rather than hanging."_s);
      gateway.shutdown();
   }
};
} // namespace com::example::httpgateway::proxy

SRISHTI_MAIN(com::example::httpgateway::proxy::ReverseProxyDemo)
