// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: argument completion (completion/complete).
//
// Completion gives prompt and resource-template arguments an
// autocomplete experience: as the user types, the client sends the partial
// value and the server answers candidate values. Registering an
// McpCompletionProvider advertises the completions capability; the provider
// sees what is being completed (a prompt name or a resource-template URI)
// plus the argument's name and partial value. Deterministic and offline.
#include "com/example/mcpserver/discovery/ReviewPrompt.hpp"
#include "com/example/mcpserver/discovery/LanguageCompletionProvider.hpp"

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpCompletion.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpNotification.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/server/McpCompletionProvider.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::discovery {

/// Runnable example: argument completion (completion/complete).
class CompletionDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpServer server =
         McpServerBuilder()
         .options(McpServerOptions()
                  .setServerName("complete-mcp"_s)
                  .setServerVersion("1.0.0"_s))
         .prompt(SafePointer<ReviewPrompt>::create())
         .completionProvider(
            SafePointer<LanguageCompletionProvider>::create())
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

      // The user typed "c" into the prompt's language argument: the codec
      // builds the params, the provider answers the candidates.
      suggest(server, context, 2_sl, "c"_s);
      suggest(server, context, 3_sl, "ja"_s);
      suggest(server, context, 4_sl, "rust"_s); // no matches: empty result
      server.shutdown();
   }

private:
   static void suggest(McpServer& server, const McpRequestContext& context,
                       slong id, const String& partial) {
      McpResponse response = server.handle(
         context,
         McpRequest(McpRequestId(id), McpConstants::completionCompleteMethod(),
                    McpCompletionCodec::encodeParams(
                       McpCompletionReference::prompt("code-review"_s),
                       McpCompletionArgument("language"_s, partial)))).get();
      McpCompletionResult result =
         McpCompletionCodec::decodeResult(response.getResult().asObject());

      StringBuilder values;

      for (sint index = 0_si; index < result.getValues().size(); index++) {
         if (index > 0_si) {
            values.append(", "_s);
         }
         values.append(result.getValues().get(index));
      }
      System::out.formatln("\"{}\" -> [{}]"_s, partial, values);
   }
};
} // namespace com::example::mcpserver::discovery

SRISHTI_MAIN(com::example::mcpserver::discovery::CompletionDemo)
