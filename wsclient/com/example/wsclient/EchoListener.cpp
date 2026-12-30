/*
 * WebSocket listener that echoes one greeting and signals when the session ends.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/wsclient/EchoListener.hpp"

#include "com/srishticpp/lang/System.hpp"

namespace com::example::wsclient {

struct EchoListener::Data {
   CountDownLatch dDone { null };
};

EchoListener::EchoListener(CountDownLatch done)
   : mData(SafePointer<Data>::create()) {
   mData->dDone = done;
}

EchoListener::~EchoListener() = default;

void EchoListener::onOpen(WebSocketSession& session) {
   System::out.println("connected; sending greeting"_s);
   session.sendText("hello from Srishti"_s);
}

void EchoListener::onText(WebSocketSession& session, const String& text) {
   System::out.println("received: "_s + text);
   session.close();
}

void EchoListener::onClose(WebSocketSession&, const WebSocketCloseStatus&) {
   mData->dDone.countDown();
}

void EchoListener::onError(WebSocketSession&, const Throwable& error) {
   System::out.println("websocket error: "_s + error.getMessage());
   mData->dDone.countDown();
}
} // namespace com::example::wsclient
