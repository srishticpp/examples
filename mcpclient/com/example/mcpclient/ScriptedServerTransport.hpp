/*
 * Scripted in-memory client transport that plays a small MCP server.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPCLIENT_SCRIPTEDSERVERTRANSPORT_HPP
#define COM_EXAMPLE_MCPCLIENT_SCRIPTEDSERVERTRANSPORT_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/mcp/McpMessage.hpp"
#include "com/srishticpp/mcp/client/McpClientTransport.hpp"
#include "com/srishticpp/mcp/client/McpClientTransportListener.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"

namespace com::example::mcpclient {

/// @cond INTERNAL
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::mcp::client;
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::mcp;
/// @endcond

/// A scripted in-memory server: enough of the protocol for the demo. A real
/// transport moves the same messages over a child process or HTTP instead.
class ScriptedServerTransport final : public McpClientTransport {
public:
   /// @brief Creates an instance with its initial state.
   ScriptedServerTransport();

   ~ScriptedServerTransport() override;

   /// @brief Implements connect() for this example; see the definition.
   void connect(const SafePointer<McpClientTransportListener>& listener) override;

   /// @brief Implements send() for this example; see the definition.
   void send(const McpMessage& message) override;

   /// @brief Implements close() for this example; see the definition.
   void close() override;

   /// @brief Implements isOpen() for this example; see the definition.
   sbool isOpen() const override;

private:
   void deliver(const McpResponse& response);

   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::mcpclient

#endif // COM_EXAMPLE_MCPCLIENT_SCRIPTEDSERVERTRANSPORT_HPP
