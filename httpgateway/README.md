# httpgateway examples

## Module purpose

Reverse proxy, routing and load balancing for HTTP

## Required installation feature

Install the SDK with the `httpgateway` feature selected; these examples are then staged under `<version>/examples/httpgateway/`.

## Primary namespace

`com::srishticpp::http::gateway`

## Start here

[`com/example/httpgateway/basic/HelloDemo.cpp`](com/example/httpgateway/basic/HelloDemo.cpp) — The smallest gateway that answers: one site, one fixed response.

## Examples by capability

### basic

The smallest program that works. Read this first.

- [`com/example/httpgateway/basic/HelloDemo.cpp`](com/example/httpgateway/basic/HelloDemo.cpp) — The smallest gateway that answers: one site, one fixed response.

### configuration

Shape behaviour through builder options rather than code.

- [`com/example/httpgateway/configuration/ConfigFileDemo.cpp`](com/example/httpgateway/configuration/ConfigFileDemo.cpp) — Running a gateway from a JSON file, and reloading it without dropping a request. _(needs a reachable server)_

### operations

Run it in production: health, metrics, draining, limits.

- [`com/example/httpgateway/operations/HealthAndDrainDemo.cpp`](com/example/httpgateway/operations/HealthAndDrainDemo.cpp) — Watching instance health and taking one out of service without dropping a request.
- [`com/example/httpgateway/operations/ObservabilityDemo.cpp`](com/example/httpgateway/operations/ObservabilityDemo.cpp) — Reading a gateway's own metrics, and turning its access log on.

### proxy

Forward requests to backends, with balancing and health checks.

- [`com/example/httpgateway/proxy/ReverseProxyDemo.cpp`](com/example/httpgateway/proxy/ReverseProxyDemo.cpp) — Forwarding to an application, load balanced across two instances.

### staticsite

Serve a directory of files, with single-page fallback.

- [`com/example/httpgateway/staticsite/StaticSiteDemo.cpp`](com/example/httpgateway/staticsite/StaticSiteDemo.cpp) — Serving a website's files, with a single-page fallback and a protected area.

### virtualhosts

Select a site by the Host header.

- [`com/example/httpgateway/virtualhosts/VirtualHostsDemo.cpp`](com/example/httpgateway/virtualhosts/VirtualHostsDemo.cpp) — Two sites on one port, selected by the Host header.

## APIs demonstrated

`AccessLogPolicy`, `File`, `FixedResponse`, `GatewayConfigLoader`, `GatewayConfigurationException`, `GatewayRoute`, `GatewayRouteBuilder`, `HealthCheck`, `HttpGateway`, `LoadBalancingPolicy`, `MeterId`, `MeterRegistry`, `ProxyRetryPolicy`, `ProxyTimeoutPolicy`, `StaticResourcePolicy`, `TargetHealth`, `Thread`, `UnknownHostOptions`, `Upstream`, `UpstreamBuilder`, `UpstreamTarget`, `VirtualHost`, `VirtualHostBuilder`

## Dependencies

These examples also use: [`auth`](../auth/), [`collection`](../collection/), [`concurrent`](../concurrent/), [`config`](../config/), [`context`](../context/), [`crypto`](../crypto/), `http`, `http3`, [`httpclient`](../httpclient/), [`httpserver`](../httpserver/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`log`](../log/), [`net`](../net/), [`nio`](../nio/), [`observability`](../observability/), `quic`, [`resilience`](../resilience/), [`templates`](../templates/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), `ws`, [`wsclient`](../wsclient/), [`xml`](../xml/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/httpgateway/configuration/ConfigFileDemo.cpp` — needs a reachable server.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target HttpGatewayHelloDemo
../build/httpgateway/HttpGatewayHelloDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/httpgateway/HttpGatewayHelloDemo` becomes `../build/httpgateway/Release/HttpGatewayHelloDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/httpgateway/basic/HelloDemo.cpp -o HttpGatewayHelloDemo && ./HttpGatewayHelloDemo
```
