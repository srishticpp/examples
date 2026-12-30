/*
 * Tool that measures text, served over stdio.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_TRANSPORTS_TEXTLENGTHTOOL_HPP
#define COM_EXAMPLE_MCPSERVER_TRANSPORTS_TEXTLENGTHTOOL_HPP

#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/mcp/server/McpRequestContext.hpp"
#include "com/srishticpp/mcp/server/McpTool.hpp"
#include "com/srishticpp/mcp/McpToolResult.hpp"

namespace com::example::mcpserver::transports {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::json;
using namespace ::com::srishticpp::lang;
/// @endcond

/// A tool that answers with the length of its "text" argument.
class TextLengthTool final : public McpTool {
public:
   /// @brief Implements getName() for this example; see the definition.
   String getName() const override;

   /// @brief Implements getDescription() for this example; see the definition.
   String getDescription() const override;

   /// @brief Implements getInputSchema() for this example; see the definition.
   JsonObject getInputSchema() const override;

   /// @brief Implements call() for this example; see the definition.
   CompletableFuture<McpToolResult> call(const McpRequestContext& context, const JsonObject& arguments) override;
};
} // namespace com::example::mcpserver::transports

#endif // COM_EXAMPLE_MCPSERVER_TRANSPORTS_TEXTLENGTHTOOL_HPP
