/*
 * Reading a gateway's own metrics, and turning its access log on.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/FixedResponse.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/observability/AccessLogPolicy.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRoute.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRouteBuilder.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/observability/metrics/MeterId.hpp"
#include "com/srishticpp/observability/metrics/MeterRegistry.hpp"

using namespace com::srishticpp::http::gateway::observability;
using namespace com::srishticpp::http::gateway::route;
using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::observability::metrics;

namespace com::example::httpgateway::operations {

/// Runnable example: Reading a gateway's own metrics, and turning its access log on.
class ObservabilityDemo {
public:
   static void main(sunused const Array<String>& args) {
      // The gateway keeps no counters of its own: it records into the registry the
      // process already publishes, so gateway metrics are exported like any other.
      MeterRegistry      registry;
      HttpGatewayBuilder builder;

      builder.bindAddress("127.0.0.1"_s)
      .port(8080_si)
      .defaultResponse(FixedResponse::of(404_si))
      .metrics(registry)
      // Off by default: one line per request is a volume an operator opts into.
      // No header is ever written, at any setting. The query string is off unless
      // asked for, because query strings routinely carry tokens.
      .accessLog(AccessLogPolicy::enabled())
      .route(GatewayRoute::newBuilder()
             .exactPath("/"_s)
             .fixedResponse(FixedResponse::of(200_si, "text/plain"_s, "ok\n"_s))
             .build());
      HttpGateway gateway = builder.build();

      gateway.start();
      System::out.println("listening on port "_s + String::valueOf(gateway.port()));
      System::out.println("Send some requests, then watch the meters below."_s);

      for (sint round = 0_si; round < 5_si; ++round) {
         Thread::sleep(3000_sl);
         const Array<MeterId> ids = registry.getMeterIds();

         System::out.formatln("--- {} meters"_s, ids.length());
         for (sint i = 0_si; i < ids.length(); ++i) {
            // Every tag value came from the configuration, never from a request:
            // that is what keeps the meter count bounded no matter what is sent.
            System::out.println("    "_s + ids[i].toString());
         }
      }
      gateway.stop();
   }
};
} // namespace com::example::httpgateway::operations

SRISHTI_MAIN(com::example::httpgateway::operations::ObservabilityDemo)
