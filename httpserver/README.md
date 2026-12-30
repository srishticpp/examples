# httpserver examples

## Module purpose

HTTP server, routing, controllers, filters and views

## Required installation feature

Install the SDK with the `httpserver` feature selected; these examples are then staged under `<version>/examples/httpserver/`.

## Primary namespace

`com::srishticpp::http::server`

## Start here

[`com/example/httpserver/basic/HelloDemo.cpp`](com/example/httpserver/basic/HelloDemo.cpp) — build a server, register a route, start it and stop it.

## Examples by capability

### basic

The smallest program that works. Read this first.

- [`com/example/httpserver/basic/HelloDemo.cpp`](com/example/httpserver/basic/HelloDemo.cpp) — build a server, register a route, start it and stop it.
- [`minimal-server/com/example/httpserver/minimal/MinimalServer.cpp`](minimal-server/com/example/httpserver/minimal/MinimalServer.cpp) — copy-ready application starter: JSON-configured listeners, layered controller/service/repository code, static console, access control, graceful shutdown. _(needs credentials)_

### configuration

Shape behaviour through builder options rather than code.

- [`com/example/httpserver/configuration/BuilderOptionsDemo.cpp`](com/example/httpserver/configuration/BuilderOptionsDemo.cpp) — grouped builder options for production configuration.
- [`com/example/httpserver/configuration/ConfigEndpointDemo.cpp`](com/example/httpserver/configuration/ConfigEndpointDemo.cpp) — built-in read-only /config endpoint (loopback-only by default).

### filters

Cross-cutting request and response processing.

- [`com/example/httpserver/filters/CompressionFilterDemo.cpp`](com/example/httpserver/filters/CompressionFilterDemo.cpp) — gzip responses with a compression filter.
- [`com/example/httpserver/filters/CorsFilterDemo.cpp`](com/example/httpserver/filters/CorsFilterDemo.cpp) — enabling CORS with a built-in filter.

### operations

Run it in production: health, metrics, draining, limits.

- [`com/example/httpserver/operations/ConcurrencyLimitPatternsDemo.cpp`](com/example/httpserver/operations/ConcurrencyLimitPatternsDemo.cpp) — per-URL-pattern concurrency limits.
- [`com/example/httpserver/operations/MetricsEndpointDemo.cpp`](com/example/httpserver/operations/MetricsEndpointDemo.cpp) — built-in /metrics endpoint (Prometheus + JSON).

### routing

Map a path to the code that answers it.

- [`com/example/httpserver/routing/JsonEndpointDemo.cpp`](com/example/httpserver/routing/JsonEndpointDemo.cpp) — a route that returns a JSON document.
- [`com/example/httpserver/routing/RouteGroupDemo.cpp`](com/example/httpserver/routing/RouteGroupDemo.cpp) — grouping routes under a shared prefix.
- [`com/example/httpserver/routing/StaticFileDemo.cpp`](com/example/httpserver/routing/StaticFileDemo.cpp) — serve a file's contents from a handler.

### security

The controls that decide who gets in and how much they may do.

- [`com/example/httpserver/security/AbuseProtectionDemo.cpp`](com/example/httpserver/security/AbuseProtectionDemo.cpp) — generic abuse protection with AbuseProtectionOptions.
- [`com/example/httpserver/security/AccessControlDemo.cpp`](com/example/httpserver/security/AccessControlDemo.cpp) — file-based access control (Basic Auth + roles + URL rules).
- [`com/example/httpserver/security/ClientAddressDemo.cpp`](com/example/httpserver/security/ClientAddressDemo.cpp) — resolving the originating client address behind trusted proxies.

### websocket

Upgrade a request to a WebSocket connection.

- [`com/example/httpserver/websocket/WebSocketUpgradeDemo.cpp`](com/example/httpserver/websocket/WebSocketUpgradeDemo.cpp) — register a WebSocket route (HTTP Upgrade).

### workers

Serve from several processes so one crash cannot take the service down.

- [`com/example/httpserver/workers/WorkersCommandDemo.cpp`](com/example/httpserver/workers/WorkersCommandDemo.cpp) — workers(...).command() -- spawning workers when main() cannot.
- [`com/example/httpserver/workers/WorkersDemo.cpp`](com/example/httpserver/workers/WorkersDemo.cpp) — crash-proof serving with multi-process workers.
- [`com/example/httpserver/workers/WorkersGracefulShutdownDemo.cpp`](com/example/httpserver/workers/WorkersGracefulShutdownDemo.cpp) — graceful shutdown of a worker fleet -- in-flight.
- [`com/example/httpserver/workers/WorkersMonitoringDemo.cpp`](com/example/httpserver/workers/WorkersMonitoringDemo.cpp) — observing a worker fleet -- health counters, crash.
- [`com/example/httpserver/workers/WorkersRestartBudgetDemo.cpp`](com/example/httpserver/workers/WorkersRestartBudgetDemo.cpp) — worker restart budgets -- when a worker keeps dying,.

## APIs demonstrated

`AbuseMode`, `AbuseProtectionOptions`, `Atomic`, `Charset`, `Connection`, `ContentDecodingPolicy`, `ContextBean`, `Duration`, `DynamicArray`, `File`, `Files`, `ForwardedHeadersOptions`, `HttpClient`, `HttpCompressionFilter`, `HttpCorsFilter`, `HttpExchange`, `HttpFilter`, `HttpHandler`, `HttpMethod`, `HttpRequest`, `HttpResponse`, `HttpRouteGroup`, `HttpServer`, `HttpServerAccessControlOptions`, `HttpServerBuilder`, `HttpServerConfigEndpointOptions`, `HttpServerConfigLoader`, `HttpServerGroup`, `HttpServerHttpOptions`, `HttpServerLimitsOptions`, `HttpServerMetricsEndpointOptions`, `HttpServerOptions`, `HttpServerTimeoutOptions`, `HttpServerWorkerOptions`, `InetAddress`, `Integer`, `Json`, `JsonObject`, `LockGuard`, `LogHandler`, `LogManager`, `Mutex`, `Pair`, `PasswordHash`, `Process`, `Reader`, `Runtime`, `StringBuilder`, `Thread`, `URI`, `UUID`, `WebSocketCloseStatus`, `WebSocketHandler`, `WebSocketSession`, `Writer`

## Dependencies

These examples also use: [`auth`](../auth/), [`collection`](../collection/), [`concurrent`](../concurrent/), [`config`](../config/), [`context`](../context/), [`crypto`](../crypto/), `http`, `http3`, [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`log`](../log/), [`net`](../net/), [`nio`](../nio/), `quic`, [`templates`](../templates/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), `ws`, [`xml`](../xml/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `minimal-server/com/example/httpserver/minimal/MinimalServer.cpp` — runs offline, but needs credentials configured first.

## Notes

`RouteGroupDemo`, `CorsFilterDemo` and `CompressionFilterDemo` verify their own server by calling it back with the HTTP client, so they are built only when the HTTP Client feature is also installed. The rest need only the server.

`minimal-server/` is a copy-ready starter application rather than a demo: it is configuration-driven, keeps running until Ctrl+C, and shuts down gracefully. It has its own [README](minimal-server/README.md) covering `server.json`, the optional HTTPS + HTTP/3 listener, and creating `config/access/users.json` -- it ships no default password and refuses to start without one.

The directory is a standalone CMake project too, so it can be copied out of the SDK and built on its own against an installed Srishti.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target HttpServerHelloDemo
../build/httpserver/HttpServerHelloDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/httpserver/HttpServerHelloDemo` becomes `../build/httpserver/Release/HttpServerHelloDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/httpserver/basic/HelloHandler.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/httpserver/basic com/example/httpserver/basic/HelloDemo.cpp com/example/httpserver/basic/HelloHandler.cpp -o HttpServerHelloDemo && ./HttpServerHelloDemo
```
