/*
 * Tool that measures text, served over stdio.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/transports/TextLengthTool.hpp"

#include "com/srishticpp/json/Json.hpp"

namespace com::example::mcpserver::transports {

String TextLengthTool::getName() const {
   return("text_length"_s);
}

String TextLengthTool::getDescription() const {
   return("Returns the length of the given text"_s);
}

JsonObject TextLengthTool::getInputSchema() const {
   return(Json::parse(
             R"({"type":"object","properties":{"text":{"type":"string"}}})"_s)
          .asObject());
}

CompletableFuture<McpToolResult> TextLengthTool::call(const McpRequestContext& context, const JsonObject& arguments) {
   (void)context;
   CompletableFuture<McpToolResult> future;
   String text = arguments.getStringOr("text"_s, ""_s);
   future.complete(McpToolResult::text(String::valueOf(text.length())));
   return(future);
}
} // namespace com::example::mcpserver::transports
