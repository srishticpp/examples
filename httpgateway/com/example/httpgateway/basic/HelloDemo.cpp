/*
 * The smallest gateway that answers: one site, one fixed response.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/FixedResponse.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRoute.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRouteBuilder.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::http::gateway::route;
using namespace com::srishticpp::lang;

namespace com::example::httpgateway::basic {

/// Runnable example: The smallest gateway that answers: one site, one fixed response.
class HelloDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpGatewayBuilder builder;

      builder.bindAddress("127.0.0.1"_s)
      .port(8080_si)
      // Every request that matches no route gets this. A gateway always has an
      // answer, so the default response is required rather than optional.
      .defaultResponse(FixedResponse::of(404_si, "text/plain"_s, "no site here\n"_s))
      .route(GatewayRoute::newBuilder()
             .exactPath("/"_s)
             .fixedResponse(FixedResponse::of(200_si, "text/plain"_s, "gateway is up\n"_s))
             .build());
      HttpGateway gateway = builder.build();

      gateway.start();
      System::out.println("listening on http://127.0.0.1:"_s + String::valueOf(gateway.port()));
      System::out.println("  curl http://127.0.0.1:8080/"_s);
      System::out.println("  curl -i http://127.0.0.1:8080/anything-else"_s);
      System::out.println("Ctrl-C to stop."_s);
      // Parks until a shutdown is requested; the gateway serves on its own threads.
      gateway.shutdown();
   }
};
} // namespace com::example::httpgateway::basic

SRISHTI_MAIN(com::example::httpgateway::basic::HelloDemo)
