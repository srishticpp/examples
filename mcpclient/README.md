# mcpclient examples

## Module purpose

MCP client for tools, resources and prompts

## Required installation feature

Install the SDK with the `mcpclient` feature selected; these examples are then staged under `<version>/examples/mcpclient/`.

## Primary namespace

`com::srishticpp::mcp::client`

## Start here

[`com/example/mcpclient/ClientHandlersDemo.cpp`](com/example/mcpclient/ClientHandlersDemo.cpp) — serving the server — roots, sampling, elicitation.

## Examples by capability

### mcpclient

Everything this module does; it is small enough to keep flat.

- [`com/example/mcpclient/ClientHandlersDemo.cpp`](com/example/mcpclient/ClientHandlersDemo.cpp) — serving the server — roots, sampling, elicitation.
- [`com/example/mcpclient/ClientLoopDemo.cpp`](com/example/mcpclient/ClientLoopDemo.cpp) — the full client lifecycle against an in-memory server.
- [`com/example/mcpclient/HttpClientDemo.cpp`](com/example/mcpclient/HttpClientDemo.cpp) — talk to a remote server over Streamable HTTP. _(needs a reachable server)_
- [`com/example/mcpclient/ProcessStdioClientDemo.cpp`](com/example/mcpclient/ProcessStdioClientDemo.cpp) — spawn and own a local MCP server process.

## APIs demonstrated

`Json`, `JsonArray`, `JsonElement`, `JsonObject`, `McpClientBuilder`, `McpConstants`, `McpElicitationCodec`, `McpElicitationHandler`, `McpInitializeCodec`, `McpRequest`, `McpResponse`, `McpSamplingHandler`, `McpToolCodec`, `ProcessStdioMcpClientTransport`, `StreamableHttpMcpClientTransport`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), `http`, `http3`, [`httpclient`](../httpclient/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`log`](../log/), `mcp`, [`net`](../net/), [`nio`](../nio/), `quic`, [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/mcpclient/HttpClientDemo.cpp` — needs a reachable server.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target McpClientHandlersDemo
../build/mcpclient/McpClientHandlersDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/mcpclient/McpClientHandlersDemo` becomes `../build/mcpclient/Release/McpClientHandlersDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/mcpclient/AskingServerTransport.cpp`, `com/example/mcpclient/DemoElicitationHandler.cpp`, `com/example/mcpclient/DemoSamplingHandler.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/mcpclient com/example/mcpclient/ClientHandlersDemo.cpp com/example/mcpclient/AskingServerTransport.cpp com/example/mcpclient/DemoElicitationHandler.cpp com/example/mcpclient/DemoSamplingHandler.cpp -o McpClientHandlersDemo && ./McpClientHandlersDemo
```
