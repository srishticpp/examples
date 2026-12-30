// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Client: serving the server — roots, sampling, elicitation.
//
// MCP is bidirectional: servers may ask the CLIENT for things. Declaring
// filesystem roots, registering an McpSamplingHandler (the server wants your
// model to generate a message), or an McpElicitationHandler (the server
// wants structured input from your user) advertises the matching capability
// during initialize; the client then answers those server-initiated requests
// automatically. This sample uses a scripted transport that plays the server
// side and captures what the client answered — deterministic and offline.
#include "com/example/mcpclient/AskingServerTransport.hpp"
#include "com/example/mcpclient/DemoElicitationHandler.hpp"
#include "com/example/mcpclient/DemoSamplingHandler.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonElement.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpElicitation.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpMessageCodec.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/McpSampling.hpp"
#include "com/srishticpp/mcp/client/McpClientBuilder.hpp"
#include "com/srishticpp/mcp/client/McpElicitationHandler.hpp"
#include "com/srishticpp/mcp/client/McpSamplingHandler.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::client;
using namespace com::srishticpp::mcp;

namespace com::example::mcpclient {

/// Runnable example: serving the server — roots, sampling, elicitation.
class ClientHandlersDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<AskingServerTransport> transport =
         SafePointer<AskingServerTransport>::create();

      // Declaring roots and registering handlers advertises the roots,
      // sampling, and elicitation capabilities in initialize.
      McpClient client =
         McpClientBuilder()
         .options(McpClientOptions()
                  .setClientName("handler-client"_s)
                  .setClientVersion("1.0.0"_s))
         .transport(transport)
         .root("file:///workspace"_s, "Workspace"_s)
         .samplingHandler(SafePointer<DemoSamplingHandler>::create())
         .elicitationHandler(SafePointer<DemoElicitationHandler>::create())
         .build();

      client.connect();

      // 1. roots/list: the client answers with its declared roots.
      transport.get().ask(McpRequest(McpRequestId("srv-1"_s),
                                     McpConstants::rootsListMethod()));

      // 2. sampling/createMessage: the client runs the sampling handler.
      ArrayList<McpSamplingMessage> messages;
      messages.add(McpSamplingMessage(
                      McpRole::USER, McpTextContent("Summarize the build log."_s)));
      transport.get().ask(McpRequest(
                             McpRequestId("srv-2"_s), McpConstants::samplingCreateMessageMethod(),
                             McpSamplingCodec::encodeRequestParams(
                                McpCreateMessageRequest(messages, 100_si))));

      // 3. elicitation/create: the client runs the elicitation handler.
      JsonObject schema = Json::parse(
         R"({"type":"object","properties":{"name":{"type":"string"}}})"_s)
                          .asObject();
      transport.get().ask(McpRequest(
                             McpRequestId("srv-3"_s), McpConstants::elicitationCreateMethod(),
                             McpElicitationCodec::encodeRequestParams(
                                McpElicitRequest("What is your name?"_s, schema))));

      // 4. Anything unknown never hangs the server: METHOD_NOT_FOUND.
      transport.get().ask(McpRequest(McpRequestId("srv-4"_s),
                                     "future/feature"_s));

      client.close();
   }
};
} // namespace com::example::mcpclient

SRISHTI_MAIN(com::example::mcpclient::ClientHandlersDemo)
