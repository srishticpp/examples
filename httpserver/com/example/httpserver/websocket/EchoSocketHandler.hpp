/*
 * A WebSocket handler that greets each client and echoes its text messages.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// A WebSocket handler that greets each client and echoes its text messages.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WEBSOCKET_ECHOSOCKETHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_WEBSOCKET_ECHOSOCKETHANDLER_HPP

#include "com/srishticpp/http/server/websocket/WebSocketHandler.hpp"
#include "com/srishticpp/http/server/websocket/WebSocketSession.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ws/WebSocketCloseStatus.hpp"

namespace com::example::httpserver::websocket {
/// @cond INTERNAL
using com::srishticpp::http::server::websocket::WebSocketHandler;
using com::srishticpp::http::server::websocket::WebSocketSession;
using com::srishticpp::lang::DefaultObject;
using com::srishticpp::lang::String;
using com::srishticpp::ws::WebSocketCloseStatus;
/// @endcond

/// A WebSocket handler overrides only the callbacks it cares about; the others
/// keep their no-op defaults. DefaultObject supplies the Object boilerplate.
class EchoSocketHandler final : public WebSocketHandler, public virtual DefaultObject {
public:
   /// Greets a client as soon as its connection opens.
   void onOpen(WebSocketSession& session) override;

   /// Sends each text message back, prefixed with "echo: ".
   void onText(WebSocketSession& session, const String& text) override;

   /// Does nothing: the session is already marked closed.
   void onClose(WebSocketSession& session, const WebSocketCloseStatus& status) override;
};
} // namespace com::example::httpserver::websocket

#endif // COM_EXAMPLE_HTTPSERVER_WEBSOCKET_ECHOSOCKETHANDLER_HPP
