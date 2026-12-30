// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: expose resources and prompts alongside tools.
//
// Tools act; resources are readable context (documents, config, data a model
// may load), and prompts are reusable message templates the user picks. An
// McpResourceProvider lists what it serves and answers reads for the URIs it
// claims; an McpPrompt renders messages from caller arguments. This sample
// registers one of each and drives resources/list, resources/read, and
// prompts/get in memory — deterministic and offline.
#include "com/example/mcpserver/resources/ReviewPrompt.hpp"
#include "com/example/mcpserver/resources/ReleaseNotesProvider.hpp"

#include "com/srishticpp/json/Json.hpp"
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

namespace com::example::mcpserver::resources {

/// Runnable example: expose resources and prompts alongside tools.
class ResourcesAndPromptsDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpServer server =
         McpServerBuilder()
         .options(McpServerOptions()
                  .setServerName("docs-mcp"_s)
                  .setServerVersion("1.0.0"_s))
         .resourceProvider(SafePointer<ReleaseNotesProvider>::create())
         .prompt(SafePointer<ReviewPrompt>::create())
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

      show("resources/list"_s,
           server.handle(context,
                         McpRequest(McpRequestId(2_sl),
                                    McpConstants::resourcesListMethod())).get());

      show("resources/read"_s,
           server.handle(context,
                         McpRequest(McpRequestId(3_sl),
                                    McpConstants::resourcesReadMethod(),
                                    Json::parse(
                                       R"({"uri":"docs://release-notes"})"_s)
                                    .asObject())).get());

      show("prompts/get"_s,
           server.handle(context,
                         McpRequest(McpRequestId(4_sl),
                                    McpConstants::promptsGetMethod(),
                                    Json::parse(
                                       R"({"name":"review","arguments":{"topic":"the new MCP module"}})"_s)
                                    .asObject())).get());
      server.shutdown();
   }

private:
   static void show(const String& label, const McpResponse& response) {
      System::out.println(label + " -> "_s + McpMessageCodec::encode(response));
   }
};
} // namespace com::example::mcpserver::resources

SRISHTI_MAIN(com::example::mcpserver::resources::ResourcesAndPromptsDemo)
