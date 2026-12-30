// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: built-in read-only /config endpoint (loopback-only by default).
//
// configEndpoint(options) exposes a JSON snapshot of the server's effective configuration --
// limits/timeouts, connection caps, client-address and abuse-protection settings, endpoint
// paths, a runtime section (started/boundPort/workerMode/workerCount), and whether access
// control governs each endpoint. Secrets and file contents are never captured -- only paths and
// mode strings ("access-control" | "loopback-only").
//
// Access control: without an access-control rule covering /config the endpoint is served to
// loopback clients only and hidden (404) from everyone else. To protect it beyond loopback,
// add a rule via .accessControl(...) with a roles.json rule for "/config" -- see
// AccessControlDemo.cpp.
// This sample binds an ephemeral port, reports it, then shuts down (deterministic, offline).
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerConfigEndpointOptions.hpp"

#include "com/example/httpserver/configuration/AppHandler.hpp"

using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::configuration {

/// Serves the running configuration from a built-in endpoint beside the application route.
class ConfigEndpointDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .configEndpoint(HttpServerConfigEndpointOptions()
                         .path("/config"_s))
         .handler(SafePointer<HttpHandler>(SafePointer<AppHandler>::create()))
         .build();

      server.start();
      System::out.println("listening on port "_s + server.port());
      System::out.println("curl:    curl http://127.0.0.1:<port>/config  "
                          "(loopback-only unless an accessControl rule covers it)"_s);
      System::out.println("returns: JSON snapshot -- limits, timeouts, endpoints, runtime; secrets redacted"_s);

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::configuration

SRISHTI_MAIN(com::example::httpserver::configuration::ConfigEndpointDemo)
