/*
 * Two sites on one port, selected by the Host header.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/FixedResponse.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/host/UnknownHostOptions.hpp"
#include "com/srishticpp/http/gateway/host/VirtualHost.hpp"
#include "com/srishticpp/http/gateway/host/VirtualHostBuilder.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRoute.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRouteBuilder.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::http::gateway::host;
using namespace com::srishticpp::http::gateway::route;
using namespace com::srishticpp::lang;

namespace com::example::httpgateway::virtualhosts {

/// Runnable example: Two sites on one port, selected by the Host header.
class VirtualHostsDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpGatewayBuilder builder;

      builder.bindAddress("127.0.0.1"_s)
      .port(8080_si)
      .defaultResponse(FixedResponse::of(404_si))
      .virtualHost(siteAnswering("tools"_s, "tools.example"_s, "*.tools.example"_s,
                                 "tools site\n"_s))
      .virtualHost(siteAnswering("practice"_s, "practice.example"_s, String::EMPTY,
                                 "practice site\n"_s))
      // A request for a host nothing is configured for is refused rather than
      // served by whichever site happens to be first.
      .unknownHost(UnknownHostOptions::reject(421_si));
      HttpGateway gateway = builder.build();

      gateway.start();
      System::out.println("listening on http://127.0.0.1:"_s + String::valueOf(gateway.port()));
      System::out.println("  curl -H 'Host: tools.example'     http://127.0.0.1:8080/"_s);
      System::out.println("  curl -H 'Host: api.tools.example' http://127.0.0.1:8080/"_s);
      System::out.println("  curl -H 'Host: practice.example'  http://127.0.0.1:8080/"_s);
      System::out.println("  curl -i -H 'Host: nowhere.example' http://127.0.0.1:8080/   # 421"_s);
      gateway.shutdown();
   }

private:
   static VirtualHost siteAnswering(const String& name, const String& hostName, const String& wildcard,
                                    const String& body) {
      VirtualHostBuilder builder;

      builder.name(name).hostName(hostName);
      if (!wildcard.isEmpty()) {
         // A single-label wildcard, as RFC 6125 defines it: it matches one label,
         // so *.tools.example matches api.tools.example but not a.b.tools.example.
         (void)builder.hostName(wildcard);
      }
      (void)builder.route(GatewayRoute::newBuilder()
                          .exactPath("/"_s)
                          .fixedResponse(FixedResponse::of(200_si, "text/plain"_s, body))
                          .build());
      return(builder.build());
   }
};
} // namespace com::example::httpgateway::virtualhosts

SRISHTI_MAIN(com::example::httpgateway::virtualhosts::VirtualHostsDemo)
