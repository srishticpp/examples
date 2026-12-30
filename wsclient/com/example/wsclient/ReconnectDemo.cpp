// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti WebSocket Client: auto-reconnecting client with backoff.
//
// WebSocketReconnectClient wraps a WebSocketClient and transparently re-dials a
// dropped connection using exponential backoff -- like a phone that keeps
// redialling a busy number until it gets through, then resumes the call. You
// configure the retry budget (attempts, initial/max backoff) on the builder and
// observe progress via the extra WebSocketReconnectListener callbacks
// (onReconnectAttempt / onReconnectSuccess / onReconnectFailed). connect()
// returns a WebSocketManagedSession whose sendText() can be buffered while down.
//
// This sample needs a running WebSocket server (set WS_URL, defaults to
// ws://localhost:8080/chat). With no server reachable the reconnect attempts
// fail and, after the attempt budget is spent, the example reports it and exits
// 0 -- which is exactly the path it exercises offline.

#include "com/example/wsclient/ManagedListener.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/srishticpp/wsclient/WebSocketManagedSession.hpp"
#include "com/srishticpp/wsclient/WebSocketReconnectClient.hpp"
#include "com/srishticpp/wsclient/WebSocketReconnectListener.hpp"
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

/// Runnable example: auto-reconnecting client with backoff.
class ReconnectDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String env = System::getEnv("WS_URL"_s);
      const String url = env.isNull() ? "ws://localhost:8080/chat"_s : env;

      // Small, fast retry budget so the demo finishes quickly whether or not a
      // server is reachable.
      WebSocketReconnectClient client =
         WebSocketReconnectClient::newBuilder()
         .maxAttempts(3_si)                             // give up after 3 tries
         .initialBackoff(Duration::ofMillis(200_sl))    // first retry after 200ms
         .maxBackoff(Duration::ofSeconds(2_sl))         // cap backoff at 2s
         .reconnectOnHandshakeFailure(true)             // retry failed handshakes
         .bufferMessages(true)                          // queue sends while down
         .build();

      CountDownLatch  done(1_sl);
      ManagedListener listener(done);

      try {
         WebSocketManagedSession session = client.connect(
            WebSocketRequest::newBuilder(URI::create(url)).build(), listener);
         System::out.println("managed session created for "_s + url);
         session.sendText("buffered while reconnecting"_s);
         // Wait for either a clean close or the reconnect budget to be exhausted.
         if (!done.await(Duration::ofSeconds(10_sl))) {
            System::out.println("giving up waiting; closing"_s);
         }
         session.close();
      } catch (const Throwable&) {
         System::out.println("could not establish a managed session to "_s + url
                             + " (start a WebSocket server and set WS_URL)"_s);
      }
   }
};
} // namespace com::example::wsclient

SRISHTI_MAIN(com::example::wsclient::ReconnectDemo)
