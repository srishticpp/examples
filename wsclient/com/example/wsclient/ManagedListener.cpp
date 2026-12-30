/*
 * Reconnect listener that reports each redial and signals when the client gives up.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/wsclient/ManagedListener.hpp"

#include "com/srishticpp/lang/System.hpp"

namespace com::example::wsclient {

struct ManagedListener::Data {
   CountDownLatch dDone { null };
};

ManagedListener::ManagedListener(CountDownLatch done)
   : mData(SafePointer<Data>::create()) {
   mData->dDone = done;
}

ManagedListener::~ManagedListener() = default;

void ManagedListener::onOpen(WebSocketSession& session) {
   System::out.println("connected; sending greeting"_s);
   session.sendText("hello from a managed session"_s);
}

void ManagedListener::onText(WebSocketSession&, const String& text) {
   System::out.println("received: "_s + text);
}

void ManagedListener::onClose(WebSocketSession&, const WebSocketCloseStatus&) {
   System::out.println("session closed"_s);
   mData->dDone.countDown();
}

void ManagedListener::onReconnectAttempt(WebSocketManagedSession&, sint attempt) {
   System::out.println("reconnect attempt "_s + String::valueOf(attempt));
}

void ManagedListener::onReconnectSuccess(WebSocketManagedSession&, sint attempt) {
   System::out.println("reconnected on attempt "_s + String::valueOf(attempt));
}

void ManagedListener::onReconnectFailed(WebSocketManagedSession&, sint attempt, const Throwable& error) {
   System::out.formatln("reconnect attempt {} failed: {}"_s, attempt, error.getMessage());
   // Once the client gives up it stops calling back; release main().
   mData->dDone.countDown();
}
} // namespace com::example::wsclient
