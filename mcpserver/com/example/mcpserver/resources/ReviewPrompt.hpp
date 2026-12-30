/*
 * Prompt template that asks for a code review.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_RESOURCES_REVIEWPROMPT_HPP
#define COM_EXAMPLE_MCPSERVER_RESOURCES_REVIEWPROMPT_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/collection/HashMap.hpp"
#include "com/srishticpp/mcp/McpGetPromptResult.hpp"
#include "com/srishticpp/mcp/server/McpPrompt.hpp"
#include "com/srishticpp/mcp/McpPromptArgument.hpp"
#include "com/srishticpp/mcp/server/McpRequestContext.hpp"

namespace com::example::mcpserver::resources {

/// @cond INTERNAL
using namespace com::srishticpp::collection;
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::mcp::server;
using namespace ::com::srishticpp::lang;
/// @endcond

/// Renders a review request from a caller-supplied "topic" argument.
class ReviewPrompt final : public McpPrompt {
public:
   /// @brief Implements getName() for this example; see the definition.
   String getName() const override;

   /// @brief Implements getDescription() for this example; see the definition.
   String getDescription() const override;

   /// @brief Implements getArguments() for this example; see the definition.
   ArrayList<McpPromptArgument> getArguments() const override;

   /// @brief Implements get() for this example; see the definition.
   CompletableFuture<McpGetPromptResult> get(const McpRequestContext& context,
                                             const HashMap<String, String>& arguments) override;
};
} // namespace com::example::mcpserver::resources

#endif // COM_EXAMPLE_MCPSERVER_RESOURCES_REVIEWPROMPT_HPP
