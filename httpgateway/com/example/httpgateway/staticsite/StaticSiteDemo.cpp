/*
 * Serving a website's files, with a single-page fallback and a protected area.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/srishticpp/http/gateway/FixedResponse.hpp"
#include "com/srishticpp/http/gateway/HttpGateway.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRoute.hpp"
#include "com/srishticpp/http/gateway/route/GatewayRouteBuilder.hpp"
#include "com/srishticpp/http/gateway/staticresource/StaticResourcePolicy.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::http::gateway;
using namespace com::srishticpp::http::gateway::route;
using namespace com::srishticpp::http::gateway::staticresource;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::io;

namespace com::example::httpgateway::staticsite {

/// Runnable example: Serving a website's files, with a single-page fallback and a protected area.
class StaticSiteDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: HttpGatewayStaticSiteDemo <site-directory> [internal-directory]"_s);
         System::exit(2_si);
      }
      const File         site(args[0_si]);
      HttpGatewayBuilder builder;

      builder.bindAddress("127.0.0.1"_s)
      .port(8080_si)
      .defaultResponse(FixedResponse::of(404_si))
      .route(GatewayRoute::newBuilder()
             .path("/"_s)
             .staticContent(StaticResourcePolicy::of(site)
                            .withIndexFile("index.html"_s)
                            // A path that resolves to no file serves the shell, so
                            // a single-page application's own router can take over.
                            .withSpaFallback("/index.html"_s)
                            .withCacheControl("public, max-age=300"_s))
             .build());
      if (args.length() >= 2_si) {
         // The same gateway, the same port, but this area answers only to clients
         // on the loopback and private networks. Anyone else is told 404 rather
         // than 403, so its existence is not confirmed.
         builder.route(GatewayRoute::newBuilder()
                       .path("/internal"_s)
                       .downloadableFiles(StaticResourcePolicy::of(File(args[1_si])))
                       .allowClients(Array<String>::of("127.0.0.0/8"_s, "10.0.0.0/8"_s,
                                                       "192.168.0.0/16"_s))
                       .build());
      }
      HttpGateway gateway = builder.build();

      gateway.start();
      System::out.formatln("serving {} on http://127.0.0.1:{}"_s, site.getPath(), gateway.port());
      if (args.length() >= 2_si) {
         System::out.println("  /internal is restricted to loopback and private networks"_s);
      }
      gateway.shutdown();
   }
};
} // namespace com::example::httpgateway::staticsite

SRISHTI_MAIN(com::example::httpgateway::staticsite::StaticSiteDemo)
