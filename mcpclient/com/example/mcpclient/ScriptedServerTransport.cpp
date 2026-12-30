/*
 * Scripted in-memory client transport that plays a small MCP server.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpclient/ScriptedServerTransport.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonArray.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpToolCodec.hpp"

using namespace com::srishticpp::json;

namespace com::example::mcpclient {

struct ScriptedServerTransport::Data {
   SafePointer<McpClientTransportListener> dListener { SafePointer<McpClientTransportListener>(null) };
   sbool                                   dOpen { false };
};

ScriptedServerTransport::ScriptedServerTransport()
   : mData(SafePointer<Data>::create()) {
}

ScriptedServerTransport::~ScriptedServerTransport() = default;

void ScriptedServerTransport::connect(const SafePointer<McpClientTransportListener>& listener) {
   mData->dListener = listener;
   mData->dOpen     = true;
}

void ScriptedServerTransport::send(const McpMessage& message) {
   if (!message.isRequest()) {
      return; // notifications need no answer
   }
   const McpRequest& request = message.asRequest();

   if (request.getMethod() == McpConstants::initializeMethod()) {
      McpServerCapabilities capabilities;
      capabilities.setTools(true);
      deliver(McpResponse::success(
                 request.getId(),
                 JsonElement(McpInitializeCodec::encodeResult(McpInitializeResult(
                                                                 McpProtocolVersion::currentLegacy(), capabilities,
                                                                 McpImplementation("scripted-mcp"_s, "1.0.0"_s),
                                                                 "Call the echo tool."_s)))));
      return;
   }
   if (request.getMethod() == McpConstants::pingMethod()) {
      deliver(McpResponse::success(request.getId(),
                                   JsonElement(JsonObject())));
      return;
   }
   if (request.getMethod() == McpConstants::toolsListMethod()) {
      JsonObject schema = Json::parse(R"({"type":"object"})"_s).asObject();

      JsonArray tools;
      tools.add(McpToolCodec::encodeDefinition(
                   McpToolDefinition("echo"_s, "Echoes the value argument"_s, schema)));

      JsonObject result;
      result.put("tools"_s, tools);
      deliver(McpResponse::success(request.getId(), JsonElement(result)));
      return;
   }
   if (request.getMethod() == McpConstants::toolsCallMethod()) {
      String value = request.getParams()
                     .getObject("arguments"_s).getString("value"_s);
      deliver(McpResponse::success(
                 request.getId(),
                 JsonElement(McpToolCodec::encodeResult(McpToolResult::text(value)))));
      return;
   }
   deliver(McpResponse::failure(
              request.getId(),
              McpError(McpErrorCode::METHOD_NOT_FOUND, "unknown method"_s)));
}

void ScriptedServerTransport::close() {
   if (mData->dOpen && !mData->dListener.isNull()) {
      mData->dOpen = false;
      mData->dListener.get().onClosed("closed"_s);
   }
}

sbool ScriptedServerTransport::isOpen() const {
   return(mData->dOpen);
}

void ScriptedServerTransport::deliver(const McpResponse& response) {
   mData->dListener.get().onMessage(SafePointer<McpResponse>::create(response));
}
} // namespace com::example::mcpclient
