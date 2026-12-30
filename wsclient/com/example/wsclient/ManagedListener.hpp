/*
 * Reconnect listener that reports each redial and signals when the client gives up.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WSCLIENT_MANAGEDLISTENER_HPP
#define COM_EXAMPLE_WSCLIENT_MANAGEDLISTENER_HPP

#include "com/srishticpp/concurrent/CountDownLatch.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/srishticpp/wsclient/WebSocketManagedSession.hpp"
#include "com/srishticpp/wsclient/WebSocketReconnectListener.hpp"
#include "com/srishticpp/wsclient/WebSocketSession.hpp"

namespace com::example::wsclient {

/// @cond INTERNAL
using com::srishticpp::concurrent::CountDownLatch;
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace com::srishticpp::wsclient;
using namespace ::com::srishticpp::lang;
/// @endcond

/// WebSocketReconnectListener adds reconnect-lifecycle callbacks on top of the
/// regular WebSocketListener events. We release the latch once the reconnect
/// budget is exhausted (onReconnectFailed) or the session closes.
class ManagedListener final : public WebSocketReconnectListener, public virtual DefaultObject {
public:
   /// @brief Creates the ManagedListener.
   explicit ManagedListener(CountDownLatch done);

   ~ManagedListener() override;

   /// @brief Implements onOpen() for this example; see the definition.
   void onOpen(WebSocketSession& session) override;

   /// @brief Implements onText() for this example; see the definition.
   void onText(WebSocketSession&, const String& text) override;

   /// @brief Implements onClose() for this example; see the definition.
   void onClose(WebSocketSession&, const WebSocketCloseStatus&) override;

   /// @brief Implements onReconnectAttempt() for this example; see the definition.
   void onReconnectAttempt(WebSocketManagedSession&, sint attempt) override;

   /// @brief Implements onReconnectSuccess() for this example; see the definition.
   void onReconnectSuccess(WebSocketManagedSession&, sint attempt) override;

   /// @brief Implements onReconnectFailed() for this example; see the definition.
   void onReconnectFailed(WebSocketManagedSession&, sint attempt, const Throwable& error) override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::wsclient

#endif // COM_EXAMPLE_WSCLIENT_MANAGEDLISTENER_HPP
