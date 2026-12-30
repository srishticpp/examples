// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti WebSocket Client: connect to a server, react to events, send a frame.
//
// This sample needs a running WebSocket server to connect to (set WS_URL, e.g.
// ws://localhost:8080/chat); without one the handshake fails and the example
// reports it and exits cleanly. It shows the shape of the API: a listener for
// inbound events plus a session for outbound frames -- like a walkie-talkie
// where the listener is your earpiece and the session is your push-to-talk.

#include "com/example/wsclient/EchoListener.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/srishticpp/wsclient/WebSocketClient.hpp"
#include "com/srishticpp/wsclient/WebSocketListener.hpp"
#include "com/srishticpp/wsclient/WebSocketRequest.hpp"
#include "com/srishticpp/wsclient/WebSocketSession.hpp"
#include "com/srishticpp/time/Duration.hpp"

using com::srishticpp::concurrent::CountDownLatch;
using com::srishticpp::net::URI;
using com::srishticpp::time::Duration;
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace com::srishticpp::wsclient;
// lang namespace: String, System, Throwable and primitives.
using namespace com::srishticpp::lang;

namespace com::example::wsclient {

/// Runnable example: connect to a server, react to events, send a frame.
class ConnectDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String env = System::getEnv("WS_URL"_s);
      const String url = env.isNull() ? "ws://localhost:8080/chat"_s : env;

      WebSocketClient client =
         WebSocketClient::newBuilder().connectTimeout(Duration::ofMillis(5000_sl)).build();

      CountDownLatch done(1_sl);
      EchoListener   listener(done);

      try {
         WebSocketSession session =
            client.connect(WebSocketRequest::newBuilder(URI::create(url)).build(), listener);
         System::out.println("session opened to "_s + url);
         // connect() returns right after onOpen(); inbound frames are delivered
         // asynchronously on the reader thread. Keep the session alive until the echo
         // round-trips and the close handshake completes (onText -> close -> onClose),
         // rather than destroying it as soon as connect() returns.
         if (!done.await(Duration::ofSeconds(5_sl))) {
            System::out.println("timed out waiting for the echo reply"_s);
         }
      } catch (const Throwable&) {
         System::out.println("could not connect to "_s + url
                             + " (start a WebSocket server and set WS_URL)"_s);
      }
   }
};
} // namespace com::example::wsclient

SRISHTI_MAIN(com::example::wsclient::ConnectDemo)
