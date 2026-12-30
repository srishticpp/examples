/*
 * Watching instance health and taking one out of service without dropping a request.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/FixedResponse.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/health/HealthCheck.hpp"
#include "com/srishticpp/http/gateway/health/TargetHealth.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRoute.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRouteBuilder.hpp"
#include "com/srishticpp/http/gateway/upstream/Upstream.hpp"
#include "com/srishticpp/http/gateway/upstream/UpstreamBuilder.hpp"
#include "com/srishticpp/http/gateway/upstream/UpstreamTarget.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/resilience/circuitbreaker/CircuitBreakerConfig.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::http::gateway::health;
using namespace com::srishticpp::http::gateway::route;
using namespace com::srishticpp::http::gateway::upstream;
using namespace com::srishticpp::lang;
using com::srishticpp::resilience::circuitbreaker::CircuitBreakerConfig;
using com::srishticpp::time::Duration;

namespace com::example::httpgateway::operations {

/// Runnable example: Watching instance health and taking one out of service without dropping a request.
class HealthAndDrainDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpGatewayBuilder builder;

      builder.bindAddress("127.0.0.1"_s)
      .port(8080_si)
      .defaultResponse(FixedResponse::of(404_si))
      .upstream(Upstream::newBuilder()
                .name("app"_s)
                .target(UpstreamTarget::of("app-1"_s, "127.0.0.1"_s, 8101_si))
                .target(UpstreamTarget::of("app-2"_s, "127.0.0.1"_s, 8102_si))
                // Active probing asks a question on a schedule.
                .healthCheck(HealthCheck::of("/healthz"_s)
                             .withInterval(Duration::ofSeconds(2_sl)))
                // Passive health listens to what live traffic already answers, and
                // notices a failing instance between probes. automaticTransition is
                // required: the gateway skips an instance whose breaker is open, so
                // the breaker would otherwise never see the call that reopens it.
                .circuitBreaker(CircuitBreakerConfig::builder()
                                .automaticTransitionToHalfOpen(true)
                                .minimumNumberOfCalls(10_si)
                                .openStateDuration(Duration::ofSeconds(10_sl))
                                .build())
                .build())
      .route(GatewayRoute::newBuilder().path("/"_s).proxy("app"_s).build());
      HttpGateway gateway = builder.build();

      gateway.start();
      System::out.println("listening on port "_s + String::valueOf(gateway.port()));

      for (sint round = 0_si; round < 5_si; ++round) {
         Thread::sleep(2000_sl);
         const Array<TargetHealth> readings = gateway.health("app"_s);

         for (sint i = 0_si; i < readings.length(); ++i) {
            // One reading covers all three judgements plus what is in flight, taken
            // under one lock so the numbers describe the same moment.
            System::out.println(readings[i].toString());
         }
      }
      // Draining stops NEW requests only; the ones in flight run to completion,
      // which is what makes stopping the application behind it safe.
      System::out.println("draining app-1..."_s);
      gateway.drainTarget("app"_s, "app-1"_s);
      if (gateway.awaitDrained("app"_s, "app-1"_s, Duration::ofSeconds(30_sl))) {
         System::out.println("app-1 is empty and safe to stop"_s);
      } else {
         System::out.println("app-1 still has requests in flight after 30s"_s);
      }
      // An operator's decision outranks the gateway's own: a successful probe does
      // not put a draining instance back in rotation. Only this does.
      gateway.activateTarget("app"_s, "app-1"_s);
      gateway.stop();
   }
};
} // namespace com::example::httpgateway::operations

SRISHTI_MAIN(com::example::httpgateway::operations::HealthAndDrainDemo)
