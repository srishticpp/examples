/*
 * MCP tool that exposes GreetingService.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_TOOLS_GREETTOOL_HPP
#define COM_EXAMPLE_MCPSERVER_TOOLS_GREETTOOL_HPP

#include "com/example/mcpserver/tools/GreetingService.hpp"

#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/mcp/server/McpRequestContext.hpp"
#include "com/srishticpp/mcp/server/McpTool.hpp"
#include "com/srishticpp/mcp/McpToolResult.hpp"

namespace com::example::mcpserver::tools {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::json;
using namespace ::com::srishticpp::lang;
/// @endcond

/// The thin adapter: name, description, schema, and a call() that delegates
/// straight to the service. Tool failures should complete with
/// McpToolResult::error(...) so the model sees the failure text.
class GreetTool final : public McpTool {
public:
   /// @brief Creates the GreetTool.
   explicit GreetTool(const SafePointer<GreetingService>& service);

   ~GreetTool() override;

   /// @brief Implements getName() for this example; see the definition.
   String getName() const override;

   /// @brief Implements getDescription() for this example; see the definition.
   String getDescription() const override;

   /// @brief Implements getInputSchema() for this example; see the definition.
   JsonObject getInputSchema() const override;

   /// @brief Implements call() for this example; see the definition.
   CompletableFuture<McpToolResult> call(const McpRequestContext& context, const JsonObject& arguments) override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::mcpserver::tools

#endif // COM_EXAMPLE_MCPSERVER_TOOLS_GREETTOOL_HPP
