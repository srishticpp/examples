/*
 * WebSocket listener for the backpressure example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_WSCLIENT_QUIETLISTENER_HPP
#define COM_EXAMPLE_WSCLIENT_QUIETLISTENER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"
#include "com/srishticpp/wsclient/WebSocketListener.hpp"
#include "com/srishticpp/wsclient/WebSocketSession.hpp"

namespace com::example::wsclient {

/// @cond INTERNAL
using com::srishticpp::ws::WebSocketCloseStatus;
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::wsclient;
/// @endcond

/// Minimal listener: we only need it to satisfy connect().
class QuietListener final : public WebSocketListener, public virtual DefaultObject {
public:
   /// @brief Implements onOpen() for this example; see the definition.
   void onOpen(WebSocketSession& session) override;

   /// @brief Implements onClose() for this example; see the definition.
   void onClose(WebSocketSession&, const WebSocketCloseStatus&) override;

   /// @brief Implements onError() for this example; see the definition.
   void onError(WebSocketSession&, const Throwable& error) override;
};
} // namespace com::example::wsclient

#endif // COM_EXAMPLE_WSCLIENT_QUIETLISTENER_HPP
