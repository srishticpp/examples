/*
 * MCP tool that exposes GreetingService.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/tools/GreetTool.hpp"

#include "com/srishticpp/json/Json.hpp"

namespace com::example::mcpserver::tools {

struct GreetTool::Data {
   SafePointer<GreetingService> dService;
};

GreetTool::GreetTool(const SafePointer<GreetingService>& service)
   : mData(SafePointer<Data>::create()) {
   mData->dService = service;
}

GreetTool::~GreetTool() = default;

String GreetTool::getName() const {
   return("greet"_s);
}

String GreetTool::getDescription() const {
   return("Greets a person by name"_s);
}

JsonObject GreetTool::getInputSchema() const {
   // JSON schemas read best as literals: parse once with Json::parse.
   return(Json::parse(
             R"({"type":"object","properties":{"name":{"type":"string"}},"required":["name"]})"_s)
          .asObject());
}

CompletableFuture<McpToolResult> GreetTool::call(const McpRequestContext& context, const JsonObject& arguments) {
   (void)context;
   CompletableFuture<McpToolResult> future;
   if (!arguments.containsKey("name"_s)) {
      future.complete(McpToolResult::error("name is required"_s));
      return(future);
   }
   future.complete(
      McpToolResult::text(mData->dService.get().greet(arguments.getString("name"_s))));
   return(future);
}
} // namespace com::example::mcpserver::tools
