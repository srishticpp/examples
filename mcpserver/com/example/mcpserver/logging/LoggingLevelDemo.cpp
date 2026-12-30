// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: client-controlled log levels (logging/setLevel).
//
// A server with the logging capability lets the CLIENT choose the minimum
// severity it wants to receive as notifications/message. The engine tracks
// the requested level; transports consult shouldLog() before pushing a
// message and encode payloads with McpLoggingCodec. Levels mirror RFC 5424
// (debug .. emergency). This sample flips the level at runtime and shows
// the gate plus an encoded log payload — deterministic and offline.
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpLogging.hpp"
#include "com/srishticpp/mcp/McpNotification.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::logging {

/// Runnable example: client-controlled log levels (logging/setLevel).
class LoggingLevelDemo {
public:
   static void main(sunused const Array<String>& args) {
      // .logging() advertises the logging capability in initialize.
      McpServer server = McpServerBuilder()
                         .options(McpServerOptions()
                                  .setServerName("logging-mcp"_s)
                                  .setServerVersion("1.0.0"_s))
                         .logging()
                         .build();

      McpRequestContext    context("demo"_s);
      McpInitializeRequest initialize(
         McpProtocolVersion::currentLegacy(), McpClientCapabilities(),
         McpImplementation("demo-client"_s, "1.0.0"_s));

      (void)server.handle(context,
                          McpRequest(McpRequestId(1_sl),
                                     McpConstants::initializeMethod(),
                                     McpInitializeCodec::encodeRequestParams(
                                        initialize))).get();
      (void)server.handle(context, McpNotification(
                             McpConstants::initializedNotificationMethod())).get();

      // Until the client asks otherwise, the minimum severity is info.
      show(server);

      // The client requests debug-level detail...
      (void)server.handle(context,
                          McpRequest(McpRequestId(2_sl),
                                     McpConstants::loggingSetLevelMethod(),
                                     McpLoggingCodec::encodeSetLevelParams(
                                        McpLoggingLevel::Debug))).get();
      show(server);

      // ...then quiets things down to errors only.
      (void)server.handle(context,
                          McpRequest(McpRequestId(3_sl),
                                     McpConstants::loggingSetLevelMethod(),
                                     McpLoggingCodec::encodeSetLevelParams(
                                        McpLoggingLevel::Error))).get();
      show(server);

      // What a transport pushes when a message passes the gate: the encoded
      // notifications/message payload. Data is arbitrary JSON.
      McpLogMessage message(
         McpLoggingLevel::Warning, "com.example.indexer"_s,
         Json::parse(R"({"event":"reindex-slow","seconds":12})"_s));
      System::out.println("wire payload  = "_s +
                          McpLoggingCodec::encodeLogMessage(message).toJson());
      server.shutdown();
   }

private:
   static void show(McpServer& server) {
      System::out.formatln(
         "level={}  debug passes? {}  warning passes? {}"_s,
         McpLoggingCodec::levelName(server.getLoggingLevel()), server.shouldLog(McpLoggingLevel::Debug),
         server.shouldLog(McpLoggingLevel::Warning));
   }
};
} // namespace com::example::mcpserver::logging

SRISHTI_MAIN(com::example::mcpserver::logging::LoggingLevelDemo)
