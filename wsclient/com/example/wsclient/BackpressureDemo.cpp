// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti WebSocket Client: bounding the outbound queue (backpressure).
//
// When you send faster than the network drains, unbounded buffering eventually
// exhausts memory. The client can cap the outbound queue by message count and
// bytes, and a WebSocketOutboundQueueOverflowPolicy decides what happens when
// the cap is hit: FAIL_FAST rejects the send, DROP_NEWEST discards the incoming
// message, DROP_OLDEST evicts the stalest queued message to make room. Here we
// configure a small bounded queue with DROP_OLDEST and print the resolved config.
//
// This sample needs a running WebSocket server to actually send (set WS_URL);
// with none reachable it reports the failed connect and exits cleanly.
#include "com/example/wsclient/QuietListener.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/net/URI.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/srishticpp/wsclient/WebSocketClient.hpp"
#include "com/srishticpp/wsclient/WebSocketListener.hpp"
#include "com/srishticpp/wsclient/WebSocketOutboundQueueOverflowPolicy.hpp"
#include "com/srishticpp/wsclient/WebSocketRequest.hpp"
#include "com/srishticpp/wsclient/WebSocketSession.hpp"

using com::srishticpp::net::URI;
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::wsclient;

namespace com::example::wsclient {

/// Runnable example: bounding the outbound queue (backpressure).
class BackpressureDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String env = System::getEnv("WS_URL"_s);
      const String url = env.isNull() ? "ws://localhost:8080/chat"_s : env;

      // Cap the outbound queue and evict the oldest message on overflow.
      WebSocketClient client =
         WebSocketClient::newBuilder()
         .outboundQueue(true)
         .maxOutboundQueueMessages(8_si)
         .maxOutboundQueueBytes(64_sl * 1024_sl)
         .outboundQueueOverflowPolicy(
            WebSocketOutboundQueueOverflowPolicy::DROP_OLDEST())
         .build();

      // The resolved configuration is readable back off the client.
      System::out.println("outbound queue enabled = "_s + client.outboundQueue());
      System::out.println("max queued messages    = "_s +
                          client.maxOutboundQueueMessages());
      System::out.println("overflow policy        = "_s +
                          client.outboundQueueOverflowPolicy().name());

      QuietListener listener;
      try {
         WebSocketSession session =
            client.connect(WebSocketRequest::newBuilder(URI::create(url)).build(), listener);
         System::out.println("session opened to "_s + url);
      } catch (const Throwable&) {
         System::out.println("could not connect to "_s + url +
                             " (start a WebSocket server and set WS_URL)"_s);
      }
   }
};
} // namespace com::example::wsclient

SRISHTI_MAIN(com::example::wsclient::BackpressureDemo)
