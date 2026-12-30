// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti WebSocket Client: per-message compression (permessage-deflate).
//
// WebSocket supports the permessage-deflate extension, which compresses message
// payloads on the wire. Enable it on the builder and the client negotiates it
// during the handshake; only messages at least compressionMinBytes long are
// compressed, so tiny frames skip the overhead. This trades CPU for bandwidth --
// worth it for large or repetitive text payloads. Here we enable it and print
// the resolved settings.
//
// This sample needs a running WebSocket server (set WS_URL) to negotiate the
// extension; with none reachable it reports the failed connect and exits cleanly.
#include "com/example/wsclient/CompressListener.hpp"

#include "com/srishticpp/lang/Main.hpp"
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

using com::srishticpp::net::URI;
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::wsclient;

namespace com::example::wsclient {

/// Runnable example: per-message compression (permessage-deflate).
class CompressionDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String env = System::getEnv("WS_URL"_s);
      const String url = env.isNull() ? "ws://localhost:8080/chat"_s : env;

      // Negotiate permessage-deflate; only compress messages >= 256 bytes.
      WebSocketClient client = WebSocketClient::newBuilder()
                               .compression(true)
                               .compressionMinBytes(256_sl)
                               .build();

      System::out.println("compression enabled  = "_s + client.compression());
      System::out.println("compression min bytes = "_s + client.compressionMinBytes());

      CompressListener listener;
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

SRISHTI_MAIN(com::example::wsclient::CompressionDemo)
