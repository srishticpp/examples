// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti HTTP Server: register a WebSocket route (HTTP Upgrade).
//
// A WebSocket route turns an ordinary HTTP/1.1 request into a long-lived,
// bidirectional channel via the Upgrade handshake -- like swapping a one-shot
// letter exchange for an open phone line. Register the route on the builder with
// webSocketRoute(path, handler); the server performs the 101 Switching Protocols
// handshake, then drives your handler's lifecycle callbacks (onOpen, onText,
// onClose, ...). This handler echoes text back to the client.
//
// To stay deterministic and offline the example binds an ephemeral port and
// stops immediately; a real server would keep running for clients to connect to
// ws://host:port/echo.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/websocket/WebSocketHandler.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/example/httpserver/websocket/EchoSocketHandler.hpp"

using com::srishticpp::http::server::HttpServer;
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace com::srishticpp::http::server::websocket;
// lang namespace: String, System, SafePointer, Array, primitives.
using namespace com::srishticpp::lang;

namespace com::example::httpserver::websocket {

/// Registers a WebSocket route that upgrades an HTTP connection.
class WebSocketUpgradeDemo {
public:
   static void main(sunused const Array<String>& args) {
      HttpServer server =
         HttpServer::newBuilder()
         .port(0_si)
         .webSocketRoute(
            "/echo"_s,
            SafePointer<WebSocketHandler>(SafePointer<EchoSocketHandler>::create()))
         .build();

      server.start();
      System::out.println("WebSocket route on port "_s + server.port()
                          + " path /echo"_s);
      System::out.println("connect with ws://localhost:"_s + server.port()
                          + "/echo"_s);

      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::httpserver::websocket

SRISHTI_MAIN(com::example::httpserver::websocket::WebSocketUpgradeDemo)
