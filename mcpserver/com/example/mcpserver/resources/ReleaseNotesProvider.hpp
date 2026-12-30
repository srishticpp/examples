/*
 * Resource provider that serves release notes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_RESOURCES_RELEASENOTESPROVIDER_HPP
#define COM_EXAMPLE_MCPSERVER_RESOURCES_RELEASENOTESPROVIDER_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/concurrent/CompletableFuture.hpp"
#include "com/srishticpp/mcp/server/McpRequestContext.hpp"
#include "com/srishticpp/mcp/McpResourceContents.hpp"
#include "com/srishticpp/mcp/McpResourceDefinition.hpp"
#include "com/srishticpp/mcp/server/McpResourceProvider.hpp"

namespace com::example::mcpserver::resources {

/// @cond INTERNAL
using namespace com::srishticpp::collection;
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;
using namespace ::com::srishticpp::lang;
/// @endcond

/// Serves one in-memory document. A real provider would front a file tree,
/// a database, or a service — and throw McpServerException with
/// RESOURCE_NOT_FOUND for URIs it claims but cannot find.
class ReleaseNotesProvider final : public McpResourceProvider {
public:
   /// @brief Implements listResources() for this example; see the definition.
   ArrayList<McpResourceDefinition> listResources() const override;

   /// @brief Implements handles() for this example; see the definition.
   sbool handles(const String& uri) const override;

   /// @brief Implements read() for this example; see the definition.
   CompletableFuture<McpResourceContents> read(const McpRequestContext& context, const String& uri) override;
};
} // namespace com::example::mcpserver::resources

#endif // COM_EXAMPLE_MCPSERVER_RESOURCES_RELEASENOTESPROVIDER_HPP
