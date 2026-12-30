// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: gzip responses with a compression filter.
//
// HttpCompressionFilter compresses response bodies when the client advertises
// Accept-Encoding: gzip, shrinking what goes over the wire for free. Attach it
// with builder.filter(...) and your handlers stay unchanged. To make the effect
// visible, this sample's loopback client disables automatic decoding
// (ContentDecodingPolicy::NEVER) so it receives the raw gzip bytes and can
// compare the compressed size against the original -- a full round-trip, offline.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/http/client/ContentDecodingPolicy.hpp"
#include "com/srishticpp/http/client/HttpClient.hpp"
#include "com/srishticpp/http/client/HttpRequest.hpp"
#include "com/srishticpp/http/client/HttpResponse.hpp"
#include "com/srishticpp/http/server/HttpCompressionFilter.hpp"
#include "com/srishticpp/http/server/HttpFilter.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"

#include "com/example/httpserver/filters/ReportHandler.hpp"

using com::srishticpp::net::URI;
using namespace com::srishticpp::http::client;
using namespace com::srishticpp::http::server;
using namespace com::srishticpp::lang;

namespace com::example::httpserver::filters {

/// Calls back its own server to show the compression filter shrinking a response.
class CompressionFilterDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<HttpCompressionFilter> gzip = SafePointer<HttpCompressionFilter>::create();

      gzip->enabled(true);

      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .filter(SafePointer<HttpFilter>(gzip))
         .get("/report"_s,
              SafePointer<HttpHandler>(SafePointer<ReportHandler>::create()))
         .build();
      server.start();
      const sint port = server.port();
      System::out.println("server on port "_s + port);

      // Keep the raw bytes so we can see the gzip encoding rather than auto-decoding.
      const HttpClient client = HttpClient::newBuilder()
                                .contentDecodingPolicy(ContentDecodingPolicy::NEVER())
                                .build();
      const HttpRequest request =
         HttpRequest::newBuilder(
            URI::create("http://127.0.0.1:"_s + port + "/report"_s))
         .header("accept-encoding"_s, "gzip"_s)
         .GET()
         .build();
      const HttpResponse response = client.send(request);

      System::out.println("status           = "_s + response.statusCode());
      System::out.println("content-encoding = "_s +
                          response.headers().get("content-encoding"_s));
      System::out.println("compressed bytes = "_s + response.body().length());

      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::filters

SRISHTI_MAIN(com::example::httpserver::filters::CompressionFilterDemo)
