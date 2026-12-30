/*
 * Resource provider that serves release notes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/resources/ReleaseNotesProvider.hpp"

namespace com::example::mcpserver::resources {

ArrayList<McpResourceDefinition> ReleaseNotesProvider::listResources() const {
   ArrayList<McpResourceDefinition> resources;

   resources.add(McpResourceDefinition(
                    "docs://release-notes"_s, "Release notes"_s,
                    "What changed in this release"_s, "text/markdown"_s));
   return(resources);
}

sbool ReleaseNotesProvider::handles(const String& uri) const {
   return(uri == "docs://release-notes"_s);
}

CompletableFuture<McpResourceContents> ReleaseNotesProvider::read(const McpRequestContext& context, const String& uri) {
   (void)context;
   CompletableFuture<McpResourceContents> future;
   future.complete(McpResourceContents(
                      uri, "text/markdown"_s, "# 1.0.0\n- first MCP release\n"_s));
   return(future);
}
} // namespace com::example::mcpserver::resources
