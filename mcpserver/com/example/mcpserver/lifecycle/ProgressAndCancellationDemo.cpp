// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: progress reporting, cooperative cancellation, timeouts.
//
// Long-running tools stay responsive three ways: they report progress
// through the request context (delivered as notifications/progress when the
// requester opted in via params._meta.progressToken), they poll
// context.isCancelled() and stop early, and the engine's tool-call timeout
// (McpServerOptions::setToolCallTimeoutMillis) cuts off a tool that ignores
// both — producing a tool execution failure (isError result), never a
// protocol error. This sample runs a deliberately slow tool against a tight
// timeout and prints what the requester would see. Offline; step counts
// vary with scheduling, the outcome does not.
#include "com/example/mcpserver/lifecycle/CountdownTool.hpp"
#include "com/example/mcpserver/lifecycle/PrintingReporter.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpMessageCodec.hpp"
#include "com/srishticpp/mcp/McpNotification.hpp"
#include "com/srishticpp/mcp/McpProgress.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/McpToolCodec.hpp"
#include "com/srishticpp/mcp/server/McpProgressReporter.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::lifecycle {

/// Runnable example: progress reporting, cooperative cancellation, timeouts.
class ProgressAndCancellationDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<CountdownTool> tool = SafePointer<CountdownTool>::create();
      McpServer server =
         McpServerBuilder()
         .options(McpServerOptions()
                  .setServerName("slow-mcp"_s)
                  .setServerVersion("1.0.0"_s)
                  // Ten 20 ms steps against a 70 ms budget: the
                  // engine cancels the context and answers a
                  // "timed out" tool failure.
                  .setToolCallTimeoutMillis(70_sl))
         .tool(tool)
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

      // The requester opts into progress with params._meta.progressToken; the
      // transport installs the reporter (here: our printing one).
      context.setProgressReporter(SafePointer<PrintingReporter>::create());

      McpResponse response = server.handle(
         context,
         McpRequest(McpRequestId(2_sl), McpConstants::toolsCallMethod(),
                    Json::parse(
                       R"({"name":"countdown","arguments":{},"_meta":{"progressToken":"op-1"}})"_s)
                    .asObject())).get();
      tool.get().join();

      McpToolResult result =
         McpToolCodec::decodeResult(response.getResult().asObject());
      System::out.println("tool failed = "_s + result.isError());
      System::out.println("tool said   = "_s +
                          result.getContent().get(0_si).getText());
      System::out.println("metrics     = "_s + server.metrics().toString());
      server.shutdown();
   }
};
} // namespace com::example::mcpserver::lifecycle

SRISHTI_MAIN(com::example::mcpserver::lifecycle::ProgressAndCancellationDemo)
