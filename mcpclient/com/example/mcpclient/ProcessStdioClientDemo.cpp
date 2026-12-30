// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti MCP Client: spawn and own a local MCP server process.
//
// ProcessStdioMcpClientTransport is the usual way to use a local MCP server:
// connect() launches the executable, wires newline framing over the child's
// stdin/stdout, drains its stderr in the background, and close() shuts it
// down cleanly (stdin EOF, bounded wait, then destroy). The command is
// argv-style and never goes through a shell — no quoting or interpolation
// surprises. Pass a server command to try it, e.g.:
//
//   McpClientProcessStdioClientDemo npx -y @modelcontextprotocol/server-everything
//
// Without arguments this prints usage and exits, so automated smoke runs
// stay deterministic.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/mcp/client/McpClientBuilder.hpp"
#include "com/srishticpp/mcp/client/transport/stdio/ProcessStdioMcpClientTransport.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::mcp;
using namespace com::srishticpp::mcp::client;
using namespace com::srishticpp::mcp::client::transport::stdio;

namespace com::example::mcpclient {

/// Runnable example: spawn and own a local MCP server process.
class ProcessStdioClientDemo {
public:
   static void main(const Array<String>& args) {
      // The server command is the first argument, and its own arguments follow it.
      if (args.length() == 0_si) {
         System::out.println("usage: ProcessStdioClientDemo <server-command> [args...]"_s);
         System::out.println("spawns the command as an MCP server over STDIO,"_s);
         System::out.println("lists its tools, and shuts it down."_s);
         return;
      }

      // Build the transport: executable + verbatim arguments + environment
      // overrides. startupTimeoutMillis also bounds the graceful-exit wait.
      ProcessStdioMcpClientTransport::Builder builder =
         ProcessStdioMcpClientTransport::builder()
         .command(args[0_si])
         .environment("MCP_DEMO"_s, "1"_s)
         .startupTimeoutMillis(10000_sl);
      for (sint index = 1_si; index < args.length(); index++) {
         builder.argument(args[index]);
      }

      McpClient client = McpClientBuilder()
                         .options(McpClientOptions()
                                  .setClientName("process-demo"_s)
                                  .setClientVersion("1.0.0"_s)
                                  .setRequestTimeoutMillis(15000_sl))
                         .transport(builder.build())
                         .build();

      try {
         client.connect(); // spawns the child and runs the handshake
         System::out.formatln(
            "connected to {} {}"_s,
            client.getServerInfo().getName(), client.getServerInfo().getVersion());

         ArrayList<McpToolDefinition> tools = client.listTools().get();
         System::out.println("tools advertised: "_s + tools.size());
         for (sint index = 0_si; index < tools.size(); index++) {
            System::out.formatln(
               "  - {}: {}"_s,
               tools.get(index).getName(), tools.get(index).getDescription());
         }
      } catch (const Throwable& failure) {
         System::out.println("failed: "_s + failure.getMessage());
      }

      // Close the client (and with it the child): stdin EOF, bounded wait for
      // a voluntary exit, destroy only if the server ignores the signal.
      client.close();
      System::out.println("server process shut down"_s);
   }
};
} // namespace com::example::mcpclient

SRISHTI_MAIN(com::example::mcpclient::ProcessStdioClientDemo)
