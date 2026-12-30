// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Client: talk to a remote server over Streamable HTTP.
//
// StreamableHttpMcpClientTransport POSTs each JSON-RPC message to the MCP
// endpoint and tracks the Mcp-Session-Id the server issues on initialize,
// presenting it on every later request and DELETE-ing the session on
// close(). Custom headers configured on the builder (Authorization tokens,
// API keys) ride on every request. Pass an endpoint to try it, e.g.:
//
//   McpClientHttpDemo http://127.0.0.1:8080/mcp
//
// (mount StreamableHttpMcpHandler on an HttpServer route to get one — see
// the mcpserver examples). Without arguments this prints usage and exits,
// so automated smoke runs stay deterministic.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/mcp/client/McpClientBuilder.hpp"
#include "com/srishticpp/mcp/client/transport/http/StreamableHttpMcpClientTransport.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::mcp::client;
using namespace com::srishticpp::mcp::client::transport::http;

namespace com::example::mcpclient {

/// Runnable example: talk to a remote server over Streamable HTTP.
class HttpClientDemo {
public:
   static void main(const Array<String>& args) {
      // The endpoint is the first argument, args[0].
      if (args.length() == 0_si) {
         System::out.println("usage: HttpClientDemo <mcp-endpoint-url>"_s);
         System::out.println("e.g.   HttpClientDemo http://127.0.0.1:8080/mcp"_s);
         return;
      }

      SafePointer<StreamableHttpMcpClientTransport> transport =
         StreamableHttpMcpClientTransport::builder()
         .uri(args[0_si])
         // Extra headers ride on every request — the place for tokens.
         .header("X-Demo"_s, "srishti-mcp-example"_s)
         .build();

      McpClient client = McpClientBuilder()
                         .options(McpClientOptions()
                                  .setClientName("http-demo"_s)
                                  .setClientVersion("1.0.0"_s)
                                  .setRequestTimeoutMillis(15000_sl))
                         .transport(transport)
                         .build();

      try {
         client.connect(); // initialize + session issuance happen here
         System::out.formatln(
            "connected to {} {}"_s,
            client.getServerInfo().getName(), client.getServerInfo().getVersion());
         System::out.println("negotiated protocol "_s +
                             client.getProtocolVersion().value());

         ArrayList<McpToolDefinition> tools = client.listTools().get();
         System::out.println("tools advertised: "_s + tools.size());
         for (sint index = 0_si; index < tools.size(); index++) {
            System::out.formatln(
               "  - {}: {}"_s,
               tools.get(index).getName(), tools.get(index).getDescription());
         }
         // ping exists only in the legacy era; the 2026-07-28 protocol removed
         // it, and the client refuses it on a modern connection.
         if (client.getProtocolVersion().isModern()) {
            System::out.println("ping skipped (not part of the modern protocol)"_s);
         } else {
            client.ping();
            System::out.println("ping ok"_s);
         }
      } catch (const Throwable& failure) {
         System::out.println("failed: "_s + failure.getMessage());
      }

      // close() also DELETEs the server-side session.
      client.close();
      System::out.println("closed"_s);
   }
};
} // namespace com::example::mcpclient

SRISHTI_MAIN(com::example::mcpclient::HttpClientDemo)
