// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A WebSocket handler that greets each client and echoes its text messages.
#include "com/example/httpserver/websocket/EchoSocketHandler.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::websocket {
void EchoSocketHandler::onOpen(WebSocketSession& session) {
   session.sendText("welcome to the echo socket"_s);
}

void EchoSocketHandler::onText(WebSocketSession& session, const String& text) {
   session.sendText("echo: "_s + text);
}

void EchoSocketHandler::onClose(sunused WebSocketSession& session, sunused const WebSocketCloseStatus& status) {
   // Session is already marked closed; nothing to do for this demo.
}
} // namespace com::example::httpserver::websocket
