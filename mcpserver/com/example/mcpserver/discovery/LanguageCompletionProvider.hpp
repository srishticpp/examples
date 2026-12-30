/*
 * Completion provider that suggests programming languages for a prompt argument.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_DISCOVERY_LANGUAGECOMPLETIONPROVIDER_HPP
#define COM_EXAMPLE_MCPSERVER_DISCOVERY_LANGUAGECOMPLETIONPROVIDER_HPP

#include "com/srishticpp/mcp/server/McpCompletionProvider.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/mcp/server/McpRequestContext.hpp"

namespace com::example::mcpserver::discovery {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;
/// @endcond

/// Suggests programming languages for the review prompt's "language"
/// argument: prefix-filter a fixed catalogue against the partial value.
class LanguageCompletionProvider final : public McpCompletionProvider {
public:
   /// @brief Implements complete() for this example; see the definition.
   CompletableFuture<McpCompletionResult> complete(const McpRequestContext& context,
                                                   const McpCompletionReference& reference,
                                                   const McpCompletionArgument& argument) override;
};
} // namespace com::example::mcpserver::discovery

#endif // COM_EXAMPLE_MCPSERVER_DISCOVERY_LANGUAGECOMPLETIONPROVIDER_HPP
