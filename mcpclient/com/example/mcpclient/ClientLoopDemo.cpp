// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Client: the full client lifecycle against an in-memory server.
//
// McpClient owns the initialization handshake, request correlation, and the
// typed feature calls; the wire is any McpClientTransport. This sample plugs
// in a tiny scripted transport that answers the protocol inline, so the
// whole conversation — connect, discover tools, call one, ping, close — runs
// deterministically and offline. Swap the transport for
// ProcessStdioMcpClientTransport or StreamableHttpMcpClientTransport and the
// client code stays identical.
#include "com/example/mcpclient/ScriptedServerTransport.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonArray.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/McpToolCodec.hpp"
#include "com/srishticpp/mcp/client/McpClientBuilder.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::client;
using namespace com::srishticpp::mcp;

namespace com::example::mcpclient {

/// Runnable example: the full client lifecycle against an in-memory server.
class ClientLoopDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpClient client =
         McpClientBuilder()
         .options(McpClientOptions()
                  .setClientName("demo-client"_s)
                  .setClientVersion("1.0.0"_s)
                  .setRequestTimeoutMillis(5000_sl))
         .transport(SafePointer<ScriptedServerTransport>::create())
         .build();

      // connect() runs the whole handshake and records the server facts.
      client.connect();
      System::out.println("state        = "_s +
                          (client.getState() == McpClientState::READY
                             ? "READY"_s : "?"_s));
      System::out.println("server       = "_s + client.getServerInfo().getName());
      System::out.println("instructions = "_s + client.getInstructions());

      // Typed feature calls; list calls follow nextCursor pagination for you.
      ArrayList<McpToolDefinition> tools = client.listTools().get();
      System::out.formatln(
         "tools        = {} ({})"_s,
         tools.get(0_si).getName(), tools.get(0_si).getDescription());

      JsonObject arguments =
         Json::parse(R"({"value":"hello over MCP"})"_s).asObject();

      McpToolResult result = client.callTool("echo"_s, arguments).get();
      System::out.println("echo said    = "_s +
                          result.getContent().get(0_si).getText());

      client.ping();
      System::out.println("ping         = ok"_s);

      // closeGracefully drains in-flight requests before closing.
      client.closeGracefully(1000_sl);
      System::out.println("closed"_s);
   }
};
} // namespace com::example::mcpclient

SRISHTI_MAIN(com::example::mcpclient::ClientLoopDemo)
