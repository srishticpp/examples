/*
 * Replies to every request with one fixed line of text.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Replies to every request with one fixed line of text.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_ROUTING_TEXTHANDLER_HPP
#define COM_EXAMPLE_HTTPSERVER_ROUTING_TEXTHANDLER_HPP

#include "com/srishticpp/http/server/HttpExchange.hpp"
#include "com/srishticpp/http/server/HttpHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::httpserver::routing {
/// @cond INTERNAL
using com::srishticpp::http::server::HttpExchange;
using com::srishticpp::http::server::HttpHandler;
using com::srishticpp::lang::DefaultObject;
using com::srishticpp::lang::SafePointer;
using com::srishticpp::lang::String;
/// @endcond

/// A tiny handler that replies with a fixed line; RouteGroupDemo reuses it for
/// both of its routes. Immutable once built, so one instance may serve
/// concurrent requests.
class TextHandler final : public HttpHandler, public virtual DefaultObject {
public:
   /// Builds a handler that answers every request with {@code body}.
   explicit TextHandler(const String& body);

   /// Writes the body as text/plain with status 200.
   void handle(HttpExchange exchange) override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::httpserver::routing

#endif // COM_EXAMPLE_HTTPSERVER_ROUTING_TEXTHANDLER_HPP
