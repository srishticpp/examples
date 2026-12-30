// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: expose an ordinary application service as an MCP tool.
//
// The central architecture rule: an McpTool is a THIN adapter — the real
// functionality lives in a plain application service that stays callable
// directly, from HTTP controllers, and from MCP alike. This sample builds an
// engine with one tool and drives the protocol in memory (initialize ->
// notifications/initialized -> tools/list -> tools/call), so it is fully
// deterministic and offline. Transports (STDIO, Streamable HTTP) are just
// other ways to deliver the same messages.
#include "com/example/mcpserver/tools/GreetTool.hpp"
#include "com/example/mcpserver/tools/GreetingService.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpMessageCodec.hpp"
#include "com/srishticpp/mcp/McpNotification.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::tools {

/// Runnable example: expose an ordinary application service as an MCP tool.
class ToolServerDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpServer server =
         McpServerBuilder()
         .options(McpServerOptions()
                  .setServerName("greeting-mcp"_s)
                  .setServerVersion("1.0.0"_s))
         .instructions("Call the greet tool with a name."_s)
         .tool(SafePointer<GreetTool>::create(
                  SafePointer<GreetingService>::create()))
         .build();

      // The MCP handshake: initialize negotiates the protocol version and
      // advertises capabilities; notifications/initialized makes the engine
      // READY for feature requests.
      McpRequestContext    context("demo"_s);
      McpInitializeRequest initialize(
         McpProtocolVersion::currentLegacy(), McpClientCapabilities(),
         McpImplementation("demo-client"_s, "1.0.0"_s));

      show("initialize"_s,
           server.handle(context,
                         McpRequest(McpRequestId(1_sl),
                                    McpConstants::initializeMethod(),
                                    McpInitializeCodec::encodeRequestParams(
                                       initialize))).get());
      (void)server.handle(context, McpNotification(
                             McpConstants::initializedNotificationMethod())).get();

      show("tools/list"_s,
           server.handle(context,
                         McpRequest(McpRequestId(2_sl),
                                    McpConstants::toolsListMethod())).get());

      JsonObject params = Json::parse(
         R"({"name":"greet","arguments":{"name":"Maya"}})"_s).asObject();

      show("tools/call"_s,
           server.handle(context,
                         McpRequest(McpRequestId(3_sl),
                                    McpConstants::toolsCallMethod(),
                                    params)).get());

      // Every engine keeps redaction-safe counters.
      System::out.println("metrics    = "_s + server.metrics().toString());
      server.shutdown();
   }

private:
   static void show(const String& label, const McpResponse& response) {
      System::out.println(label + " -> "_s + McpMessageCodec::encode(response));
   }
};
} // namespace com::example::mcpserver::tools

SRISHTI_MAIN(com::example::mcpserver::tools::ToolServerDemo)
