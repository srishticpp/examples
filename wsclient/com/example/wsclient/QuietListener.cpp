/*
 * WebSocket listener for the backpressure example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/wsclient/QuietListener.hpp"

#include "com/srishticpp/lang/System.hpp"

namespace com::example::wsclient {

void QuietListener::onOpen(WebSocketSession& session) {
   System::out.println("connected; queue is bounded with DROP_OLDEST"_s);
   session.close();
}

void QuietListener::onClose(WebSocketSession&, const WebSocketCloseStatus&) {
}

void QuietListener::onError(WebSocketSession&, const Throwable& error) {
   System::out.println("websocket error: "_s + error.getMessage());
}
} // namespace com::example::wsclient
