// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: a route that returns a JSON document.
//
// The handler builds a JsonObject with the json module, serializes it to a
// String, and writes the UTF-8 bytes with an application/json content-type so
// clients parse it correctly -- the server-side mirror of consuming a REST API.
// Like HelloDemo it binds an ephemeral port and stops immediately, so it is
// deterministic and offline.
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"

#include "com/example/httpserver/routing/StatusHandler.hpp"

using namespace com::srishticpp::http::server;
using namespace com::srishticpp::json;
// lang namespace: String, System, SafePointer, Charset, primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::routing {

/// Serves a JSON document on GET /status.
class JsonEndpointDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .get("/status"_s,
              SafePointer<HttpHandler>(SafePointer<StatusHandler>::create()))
         .build();

      server.start();
      System::out.println("JSON endpoint on port "_s + server.port()
                          + " path /status"_s);

      // Show the exact JSON the handler would emit so the example prints something
      // useful even without a client connecting.
      JsonObject preview = Json::object();
      preview.put("service"_s, "srishti"_s)
      .put("status"_s, "ok"_s)
      .put("uptimeSeconds"_s, 42_si);
      System::out.println("sample body = "_s + preview.toJson());

      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::routing

SRISHTI_MAIN(com::example::httpserver::routing::JsonEndpointDemo)
