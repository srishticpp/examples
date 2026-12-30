// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti WebSocket Client: stream a single text message in multiple fragments.
//
// A large message can be sent in pieces using the sendText(text, last) overload:
// pass last=false for every fragment except the final one (last=true). The
// fragments travel as one logical message (a leading TEXT frame plus
// CONTINUATION frames) and are reassembled by the peer -- like mailing a long
// letter across several envelopes that the recipient staples back together.
//
// This sample needs a running WebSocket server (set WS_URL, defaults to
// ws://localhost:8080/chat); without one it reports the failure and exits 0.

#include "com/example/wsclient/StreamingListener.hpp"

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

/// Runnable example: stream a single text message in multiple fragments.
class TextStreamingDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String env = System::getEnv("WS_URL"_s);
      const String url = env.isNull() ? "ws://localhost:8080/chat"_s : env;

      WebSocketClient client =
         WebSocketClient::newBuilder().connectTimeout(Duration::ofMillis(5000_sl)).build();

      CountDownLatch    done(1_sl);
      StreamingListener listener(done);

      try {
         WebSocketSession session =
            client.connect(WebSocketRequest::newBuilder(URI::create(url)).build(), listener);
         System::out.println("session opened to "_s + url);
         if (!done.await(Duration::ofSeconds(5_sl))) {
            System::out.println("timed out waiting for the reply"_s);
         }
      } catch (const Throwable&) {
         System::out.println("could not connect to "_s + url
                             + " (start a WebSocket server and set WS_URL)"_s);
      }
   }
};
} // namespace com::example::wsclient

SRISHTI_MAIN(com::example::wsclient::TextStreamingDemo)
