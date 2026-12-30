// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: paginated list results with opaque cursors.
//
// Large registries should not travel in one response.
// McpServerOptions::setListPageSize(n) makes every list method (tools/list,
// resources/list, resources/templates/list, prompts/list) answer n entries
// at a time with a nextCursor; the requester presents it back as
// params.cursor until no cursor is returned. Cursors are opaque — invalid
// ones are rejected with INVALID_PARAMS. McpClient follows cursors
// automatically; this sample walks them by hand to show the wire mechanics.
// Deterministic and offline.
#include "com/example/mcpserver/discovery/NamedTool.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/json/JsonArray.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/McpConstants.hpp"
#include "com/srishticpp/mcp/McpInitializeCodec.hpp"
#include "com/srishticpp/mcp/McpRequest.hpp"
#include "com/srishticpp/mcp/McpNotification.hpp"
#include "com/srishticpp/mcp/McpResponse.hpp"
#include "com/srishticpp/mcp/McpToolCodec.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"

using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::discovery {

/// Runnable example: paginated list results with opaque cursors.
class PaginationDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpServer server =
         McpServerBuilder()
         .options(McpServerOptions()
                  .setServerName("paged-mcp"_s)
                  .setServerVersion("1.0.0"_s)
                  .setListPageSize(2_si))         // two entries per page
         .tool(SafePointer<NamedTool>::create("alpha"_s))
         .tool(SafePointer<NamedTool>::create("bravo"_s))
         .tool(SafePointer<NamedTool>::create("charlie"_s))
         .tool(SafePointer<NamedTool>::create("delta"_s))
         .tool(SafePointer<NamedTool>::create("echo"_s))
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

      // Walk the pages: present the returned nextCursor until none comes back.
      String cursor(null);
      slong  id   = 2_sl;
      sint   page = 1_si;
      for (;;) {
         McpResponse response = server.handle(
            context, cursor.isNull()
                       ? McpRequest(McpRequestId(id),
                                    McpConstants::toolsListMethod())
                       : McpRequest(McpRequestId(id),
                                    McpConstants::toolsListMethod(),
                                    cursorParams(cursor))).get();
         id++;

         JsonObject    result = response.getResult().asObject();
         JsonArray     tools  = result.getArray("tools"_s);
         StringBuilder names;
         for (sint index = 0_si; index < tools.size(); index++) {
            if (index > 0_si) {
               names.append(", "_s);
            }
            names.append(McpToolCodec::decodeDefinition(
                            tools.get(index).asObject()).getName());
         }
         System::out.formatln("page {}: {}"_s, page, names);
         page++;

         if (!result.containsKey("nextCursor"_s)) {
            break; // the listing is complete
         }
         cursor = result.getString("nextCursor"_s);
      }

      // Cursors are opaque: anything the server did not issue is rejected.
      McpResponse bad = server.handle(
         context, McpRequest(McpRequestId(id),
                             McpConstants::toolsListMethod(),
                             cursorParams("made-up-cursor"_s))).get();
      System::out.println("bad cursor -> error code "_s +
                          bad.getError().getCode());
      server.shutdown();
   }

private:
   static JsonObject cursorParams(const String& cursor) {
      JsonObject params;

      params.put("cursor"_s, cursor);
      return(params);
   }
};
} // namespace com::example::mcpserver::discovery

SRISHTI_MAIN(com::example::mcpserver::discovery::PaginationDemo)
