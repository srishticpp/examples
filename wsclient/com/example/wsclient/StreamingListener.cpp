/*
 * WebSocket listener that reads a streamed text message.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/wsclient/StreamingListener.hpp"

#include "com/srishticpp/lang/System.hpp"

namespace com::example::wsclient {

struct StreamingListener::Data {
   CountDownLatch dDone { null };
};

StreamingListener::StreamingListener(CountDownLatch done)
   : mData(SafePointer<Data>::create()) {
   mData->dDone = done;
}

StreamingListener::~StreamingListener() = default;

void StreamingListener::onOpen(WebSocketSession& session) {
   System::out.println("connected; streaming a fragmented message"_s);
   // last=false on every fragment except the last builds one logical message.
   session.sendText("Srishti "_s, false);
   session.sendText("streaming "_s, false);
   session.sendText("text"_s, true);
}

void StreamingListener::onText(WebSocketSession& session, const String& text) {
   System::out.println("server reassembled: "_s + text);
   session.close();
}

void StreamingListener::onClose(WebSocketSession&, const WebSocketCloseStatus&) {
   mData->dDone.countDown();
}

void StreamingListener::onError(WebSocketSession&, const Throwable& error) {
   System::out.println("websocket error: "_s + error.getMessage());
   mData->dDone.countDown();
}
} // namespace com::example::wsclient
