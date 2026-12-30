# mcpserver examples

## Module purpose

MCP server for tools, resources, prompts and tasks

## Required installation feature

Install the SDK with the `mcpserver` feature selected; these examples are then staged under `<version>/examples/mcpserver/`.

## Primary namespace

`com::srishticpp::mcp::server`

## Start here

[`com/example/mcpserver/tools/ToolServerDemo.cpp`](com/example/mcpserver/tools/ToolServerDemo.cpp) — expose an ordinary application service as an MCP tool.

## Examples by capability

### discovery

Let a client page through and complete what the server offers.

- [`com/example/mcpserver/discovery/CompletionDemo.cpp`](com/example/mcpserver/discovery/CompletionDemo.cpp) — argument completion (completion/complete).
- [`com/example/mcpserver/discovery/PaginationDemo.cpp`](com/example/mcpserver/discovery/PaginationDemo.cpp) — paginated list results with opaque cursors.

### lifecycle

Progress reporting, cancellation, and timeouts.

- [`com/example/mcpserver/lifecycle/ProgressAndCancellationDemo.cpp`](com/example/mcpserver/lifecycle/ProgressAndCancellationDemo.cpp) — progress reporting, cooperative cancellation, timeouts.

### logging

Emit and control diagnostic output.

- [`com/example/mcpserver/logging/LoggingLevelDemo.cpp`](com/example/mcpserver/logging/LoggingLevelDemo.cpp) — client-controlled log levels (logging/setLevel).

### resources

Expose data and prompts, not just callable tools.

- [`com/example/mcpserver/resources/ResourcesAndPromptsDemo.cpp`](com/example/mcpserver/resources/ResourcesAndPromptsDemo.cpp) — expose resources and prompts alongside tools.

### security

The controls that decide who gets in and how much they may do.

- [`com/example/mcpserver/security/HttpSecurityDemo.cpp`](com/example/mcpserver/security/HttpSecurityDemo.cpp) — the Streamable HTTP authorization policy.

### tools

Let the model call your code, under your control.

- [`com/example/mcpserver/tools/ToolServerDemo.cpp`](com/example/mcpserver/tools/ToolServerDemo.cpp) — expose an ordinary application service as an MCP tool.

### transports

Carry the protocol over STDIO or HTTP.

- [`com/example/mcpserver/transports/HttpHandlerDemo.cpp`](com/example/mcpserver/transports/HttpHandlerDemo.cpp) — mount the Streamable HTTP transport on an HttpServer.
- [`com/example/mcpserver/transports/StdioServerDemo.cpp`](com/example/mcpserver/transports/StdioServerDemo.cpp) — serve the protocol over newline-framed STDIO.

## APIs demonstrated

`ArrayList`, `ByteArrayInputStream`, `ByteArrayOutputStream`, `HttpServer`, `HttpServerBuilder`, `Json`, `JsonArray`, `JsonElement`, `JsonObject`, `McpCompletionArgument`, `McpCompletionCodec`, `McpCompletionProvider`, `McpCompletionResult`, `McpConstants`, `McpInitializeCodec`, `McpLogMessage`, `McpLoggingCodec`, `McpLoggingLevel`, `McpMessageCodec`, `McpNotification`, `McpPrincipal`, `McpProgressCodec`, `McpProgressNotification`, `McpProgressReporter`, `McpRequest`, `McpResponse`, `McpServerBuilder`, `McpToolCodec`, `StdioMcpServerTransport`, `StreamableHttpMcpHandler`, `StringBuilder`, `Thread`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`config`](../config/), [`context`](../context/), [`crypto`](../crypto/), `http`, `http3`, [`httpserver`](../httpserver/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`log`](../log/), `mcp`, [`net`](../net/), [`nio`](../nio/), `quic`, [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target McpServerToolDemo
../build/mcpserver/McpServerToolDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/mcpserver/McpServerToolDemo` becomes `../build/mcpserver/Release/McpServerToolDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/mcpserver/tools/GreetTool.cpp`, `com/example/mcpserver/tools/GreetingService.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/mcpserver/tools com/example/mcpserver/tools/ToolServerDemo.cpp com/example/mcpserver/tools/GreetTool.cpp com/example/mcpserver/tools/GreetingService.cpp -o McpServerToolDemo && ./McpServerToolDemo
```
