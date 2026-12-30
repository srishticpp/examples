/*
 * Long-running tool that reports progress and honours cancellation.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_LIFECYCLE_COUNTDOWNTOOL_HPP
#define COM_EXAMPLE_MCPSERVER_LIFECYCLE_COUNTDOWNTOOL_HPP

#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/mcp/server/McpRequestContext.hpp"
#include "com/srishticpp/mcp/server/McpTool.hpp"
#include "com/srishticpp/mcp/McpToolResult.hpp"

namespace com::example::mcpserver::lifecycle {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::json;
using namespace ::com::srishticpp::lang;
/// @endcond

/// A slow tool done right: it works on its own thread, reports progress each
/// step, and checks isCancelled() so a cancel or timeout stops it early.
class CountdownTool final : public McpTool {
public:
   /// @brief Creates an instance with its initial state.
   CountdownTool();

   ~CountdownTool() override;

   /// @brief Implements getName() for this example; see the definition.
   String getName() const override;

   /// @brief Implements getDescription() for this example; see the definition.
   String getDescription() const override;

   /// @brief Implements getInputSchema() for this example; see the definition.
   JsonObject getInputSchema() const override;

   /// @brief Implements call() for this example; see the definition.
   CompletableFuture<McpToolResult> call(const McpRequestContext& context, const JsonObject& arguments) override;

   /// @brief Waits for the worker thread of the last call() to finish.
   void join();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::mcpserver::lifecycle

#endif // COM_EXAMPLE_MCPSERVER_LIFECYCLE_COUNTDOWNTOOL_HPP
