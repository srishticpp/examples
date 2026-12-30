/*
 * WebSocket listener that reads a streamed text message.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WSCLIENT_STREAMINGLISTENER_HPP
#define COM_EXAMPLE_WSCLIENT_STREAMINGLISTENER_HPP

#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/srishticpp/wsclient/WebSocketListener.hpp"
#include "com/srishticpp/wsclient/WebSocketSession.hpp"

namespace com::example::wsclient {

/// @cond INTERNAL
using com::srishticpp::concurrent::CountDownLatch;
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace com::srishticpp::wsclient;
using namespace ::com::srishticpp::lang;
/// @endcond

/// On open we stream one message as three fragments, then wait for the server's
/// (reassembled) reply before closing.
class StreamingListener final : public WebSocketListener, public virtual DefaultObject {
public:
   /// @brief Creates the StreamingListener.
   explicit StreamingListener(CountDownLatch done);

   ~StreamingListener() override;

   /// @brief Implements onOpen() for this example; see the definition.
   void onOpen(WebSocketSession& session) override;

   /// @brief Implements onText() for this example; see the definition.
   void onText(WebSocketSession& session, const String& text) override;

   /// @brief Implements onClose() for this example; see the definition.
   void onClose(WebSocketSession&, const WebSocketCloseStatus&) override;

   /// @brief Implements onError() for this example; see the definition.
   void onError(WebSocketSession&, const Throwable& error) override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::wsclient

#endif // COM_EXAMPLE_WSCLIENT_STREAMINGLISTENER_HPP
