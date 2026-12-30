/*
 * WebSocket listener for the compression example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/wsclient/CompressListener.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::wsclient {

void CompressListener::onOpen(WebSocketSession& session) {
   String payload;

   for (sint i = 0_si; i < 100_si; ++i) {
      payload = payload + "compress me please "_s;
   }
   session.sendText(payload); // large enough to be worth compressing
   session.close();
}

void CompressListener::onClose(WebSocketSession&, const WebSocketCloseStatus&) {
}

void CompressListener::onError(WebSocketSession&, const Throwable& error) {
   System::out.println("websocket error: "_s + error.getMessage());
}
} // namespace com::example::wsclient
