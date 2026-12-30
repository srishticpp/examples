/*
 * Tool with nothing but a name, enough to fill a paginated tools/list.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/discovery/NamedTool.hpp"

#include "com/srishticpp/json/Json.hpp"

namespace com::example::mcpserver::discovery {

struct NamedTool::Data {
   String dName;
};

NamedTool::NamedTool(const String& name)
   : mData(SafePointer<Data>::create()) {
   mData->dName = name;
}

NamedTool::~NamedTool() = default;

String NamedTool::getName() const {
   return(mData->dName);
}

String NamedTool::getDescription() const {
   return("A demo tool"_s);
}

JsonObject NamedTool::getInputSchema() const {
   return(Json::parse(R"({"type":"object"})"_s).asObject());
}

CompletableFuture<McpToolResult> NamedTool::call(const McpRequestContext& context, const JsonObject& arguments) {
   (void)context;
   (void)arguments;
   CompletableFuture<McpToolResult> future;
   future.complete(McpToolResult::text(mData->dName));
   return(future);
}
} // namespace com::example::mcpserver::discovery
