// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: build a server, register a route, start it and stop it.
//
// HttpServer is configured through a fluent builder; start() launches a listener
// on a background thread and returns immediately (non-blocking), much like
// com.sun.net.httpserver. This sample binds an ephemeral port (port 0), reports
// it, then shuts down -- a real service would keep running until signalled, so
// it is fully deterministic and offline.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"

#include "com/example/httpserver/basic/HelloHandler.hpp"

using namespace com::srishticpp::http::server;
// lang namespace: String, System, SafePointer and primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::basic {

/// Starts a one-route server on an ephemeral port, reports it and stops.
class HelloDemo {
public:
   static void main(sunused const Array<String>& args) {
      // port(0) binds any free port; GET /hello is routed to our handler.
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .get("/hello"_s,
              SafePointer<HttpHandler>(SafePointer<HelloHandler>::create()))
         .build();

      server.start(); // returns immediately; a listener thread serves requests
      System::out.println("listening on port "_s + server.port());
      System::out.println("running = "_s + server.isRunning());

      // A real application would block until shutdown; we stop right away so the
      // example terminates.
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::basic

SRISHTI_MAIN(com::example::httpserver::basic::HelloDemo)
