// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: serve the protocol over newline-framed STDIO.
//
// STDIO is MCP's standard local transport: one JSON-RPC message per line on
// stdin, one response per line on stdout (stderr stays free for logging).
// StdioMcpServerTransport::run() reads until end of stream, drives the
// engine, and writes each response — a real server passes its process's
// standard streams and blocks in run() until the client closes stdin. This
// sample scripts the client side through in-memory streams so it stays
// deterministic and offline.
#include "com/example/mcpserver/transports/TextLengthTool.hpp"

#include "com/srishticpp/io/ByteArrayInputStream.hpp"
#include "com/srishticpp/io/ByteArrayOutputStream.hpp"
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpMessageCodec.hpp"
#include "com/srishticpp/mcp/McpNotification.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"
#include "com/srishticpp/mcp/server/transport/stdio/StdioMcpServerTransport.hpp"

using namespace com::srishticpp::io;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server::transport::stdio;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::transports {

/// Runnable example: serve the protocol over newline-framed STDIO.
class StdioServerDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpServer server = McpServerBuilder()
                         .options(McpServerOptions()
                                  .setServerName("stdio-mcp"_s)
                                  .setServerVersion("1.0.0"_s))
                         .tool(SafePointer<TextLengthTool>::create())
                         .build();

      // The scripted client conversation, one message per line — exactly the
      // bytes a real MCP client would write to the server's stdin. Messages
      // are built as typed objects and encoded by the codec; params parse
      // from JSON literals with Json::parse.
      McpInitializeRequest initialize(
         McpProtocolVersion::currentLegacy(), McpClientCapabilities(),
         McpImplementation("demo"_s, "1"_s));

      StringBuilder input;

      appendLine(input, McpRequest(McpRequestId(1_sl),
                                   McpConstants::initializeMethod(),
                                   McpInitializeCodec::encodeRequestParams(
                                      initialize)));
      appendLine(input, McpNotification(
                    McpConstants::initializedNotificationMethod()));
      appendLine(input, McpRequest(
                    McpRequestId(2_sl), McpConstants::toolsCallMethod(),
                    Json::parse(R"({"name":"text_length","arguments":{"text":"Srishti"}})"_s)
                    .asObject()));

      SafePointer<ByteArrayInputStream>  in  = SafePointer<ByteArrayInputStream>::create(input.toString().getBytes());
      SafePointer<ByteArrayOutputStream> out = SafePointer<ByteArrayOutputStream>::create();
      StdioMcpServerTransport            transport(in, out);

      // run() blocks until end of input — here the scripted stream, in a real
      // server the client closing the pipe.
      transport.run(server);

      System::out.println("server wrote:"_s);
      System::out.println(out->toString());
   }

private:
   static void appendLine(StringBuilder& input, const McpMessage& message) {
      input.append(McpMessageCodec::encode(message));
      input.append("\n"_s);
   }
};
} // namespace com::example::mcpserver::transports

SRISHTI_MAIN(com::example::mcpserver::transports::StdioServerDemo)
