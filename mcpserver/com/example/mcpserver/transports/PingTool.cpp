/*
 * Tool that answers pong, served over HTTP.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/transports/PingTool.hpp"

#include "com/srishticpp/json/Json.hpp"

using namespace com::srishticpp::json;

namespace com::example::mcpserver::transports {

String PingTool::getName() const {
   return("pong"_s);
}

String PingTool::getDescription() const {
   return("Always answers pong"_s);
}

JsonObject PingTool::getInputSchema() const {
   return(Json::parse(R"({"type":"object"})"_s).asObject());
}

CompletableFuture<McpToolResult> PingTool::call(const McpRequestContext& context, const JsonObject& arguments) {
   (void)context;
   (void)arguments;
   CompletableFuture<McpToolResult> future;
   future.complete(McpToolResult::text("pong"_s));
   return(future);
}
} // namespace com::example::mcpserver::transports
