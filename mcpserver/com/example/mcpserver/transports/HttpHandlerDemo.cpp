// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Server: mount the Streamable HTTP transport on an HttpServer.
//
// The HTTP transport is an ordinary HttpHandler — MCP never owns or starts
// the HTTP server. You mount StreamableHttpMcpHandler on any route of an
// existing HttpServer; in STATEFUL mode (the default) every client's
// initialize creates its own session engine and the response carries an
// Mcp-Session-Id header that later requests must present. This sample binds
// an ephemeral port, prints how to talk to it, then stops — deterministic
// and offline; a real service would keep running until signalled.
#include "com/example/mcpserver/transports/PingTool.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/mcp/server/McpServerBuilder.hpp"
#include "com/srishticpp/mcp/server/transport/http/StreamableHttpMcpHandler.hpp"
#include "com/srishticpp/http/server/HttpServer.hpp"
#include "com/srishticpp/http/server/HttpServerBuilder.hpp"

using com::srishticpp::http::server::HttpServer;
using namespace com::srishticpp::json;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp::server::transport::http;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;

namespace com::example::mcpserver::transports {

/// Runnable example: mount the Streamable HTTP transport on an HttpServer.
class HttpHandlerDemo {
public:
   static void main(sunused const Array<String>& args) {
      McpServer engine = McpServerBuilder()
                         .options(McpServerOptions()
                                  .setServerName("http-mcp"_s)
                                  .setServerVersion("1.0.0"_s))
                         .tool(SafePointer<PingTool>::create())
                         .build();

      // Operational limits live on the handler options: body size, session
      // capacity, per-session concurrency, and idle expiry.
      SafePointer<StreamableHttpMcpHandler> handler =
         StreamableHttpMcpHandler::builder()
         .server(engine)
         .options(StreamableHttpMcpOptions()
                  .setSessionMode(McpHttpSessionMode::STATEFUL)
                  .setMaxMessageBytes(1024_sl * 1024_sl)
                  .setMaxSessions(100_si)
                  .setMaxConcurrentRequestsPerSession(4_si)
                  .setSessionIdleTimeoutMillis(10_sl * 60_sl * 1000_sl))
         .build();

      HttpServer server = HttpServer::newBuilder()
                          .port(0_si)    // any free port
                          .route("/mcp"_s, handler)
                          .build();

      server.start();
      System::out.println("MCP endpoint: http://127.0.0.1:"_s + server.port() +
                          "/mcp"_s);
      System::out.println("POST an initialize request there; the response"_s);
      System::out.println("carries Mcp-Session-Id for every later request."_s);
      System::out.println("live sessions = "_s + handler.get().sessions().size());

      // Drain MCP first (new initializes answer 503, sessions close), then
      // stop the HTTP listener.
      handler.get().shutdown();
      server.stop();
      System::out.println("stopped"_s);
   }
};
} // namespace com::example::mcpserver::transports

SRISHTI_MAIN(com::example::mcpserver::transports::HttpHandlerDemo)
