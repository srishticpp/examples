// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: grouped builder options for production configuration.
//
// HttpServerBuilder supports two styles that freely mix. Small apps use the simple setters:
//
//   HttpServer::newBuilder().port(8080_si).handler(h).build();
//
// Production apps group related settings into fluent option objects -- serverOptions(),
// timeouts(), limits(), http2(), http3(), http()/https() -- each writing the SAME internal storage
// as its simple-setter twins, so precedence is plain "last call wins" and unset option fields
// never clobber earlier configuration:
//
//   builder.limits(HttpServerLimitsOptions().maxRequestBodyBytes(10_MB))
//          .maxRequestBodyBytes(20_MB);       // final value: 20 MB (last call wins)
//
// Machine-sizing presets carry over from the retired ResourceProtectionOptions:
//
//   .http(HttpServerHttpOptions().workers(                   // per-listener connection capacity
//       HttpServerWorkerOptions::autoDetectConnections()))   //   from CPU/memory
//   .timeouts(HttpServerTimeoutOptions::autoDetect())   // header/body/idle/write safety timeouts
//   .limits(HttpServerLimitsOptions::autoDetect())      // size ceilings + concurrency gate
//
// This sample binds an ephemeral port, reports the effective values, then shuts down
// (deterministic, offline).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerHttpOptions.hpp"
#include "com/srishticpp/http/server/HttpServerLimitsOptions.hpp"
#include "com/srishticpp/http/server/HttpServerOptions.hpp"
#include "com/srishticpp/http/server/HttpServerTimeoutOptions.hpp"
#include "com/srishticpp/http/server/HttpServerWorkerOptions.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/example/httpserver/configuration/HelloHandler.hpp"

using com::srishticpp::time::Duration;
using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::configuration {

/// Shows the builder options that tune listeners, limits and timeouts.
class BuilderOptionsDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Recommended production starting point: machine-sized presets, then override the knobs
      // this deployment knows better. autoDetect() samples CPU/memory when called, so the
      // values are deterministic and inspectable via the getters.
      HttpServerLimitsOptions limits = HttpServerLimitsOptions::autoDetect()
                                       .maxRequestBodyBytes(10485760_si);    // 10 MiB uploads

      System::out.println("autoDetect limits chose:"_s);
      System::out.println("  maxRequestBodyBytes         = "_s + limits.maxRequestBodyBytes());
      System::out.println("  maxRequestHeaderBytes       = "_s + limits.maxRequestHeaderBytes());

      HttpServer server =
         HttpServer::newBuilder()
         .serverOptions(HttpServerOptions()
                        .port(0_si)                          // ephemeral for this demo
                        .bindAddress("127.0.0.1"_s))
         // The accept queue and the connection capacity are per-LISTENER
         // properties, not server-wide ones: two listeners can be sized
         // independently, so both live on the listener's options.
         .http(HttpServerHttpOptions()
               .acceptBacklog(1024_si)
               .workers(HttpServerWorkerOptions::autoDetectConnections()))
         .timeouts(HttpServerTimeoutOptions::autoDetect()    // safety timeouts
                   .requestTimeout(Duration::ofSeconds(30_sl))
                   .idleTimeout(Duration::ofSeconds(60_sl))) // preset-then-override
         .limits(limits)
         // Both styles mix; the simple setter wins here because it runs later:
         .maxRequestHeaderCount(120_si)
         .handler(SafePointer<HttpHandler>(SafePointer<HelloHandler>::create()))
         .build();

      server.start();
      System::out.println("listening on port "_s + server.port());

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::configuration

SRISHTI_MAIN(com::example::httpserver::configuration::BuilderOptionsDemo)
