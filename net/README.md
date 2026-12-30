# net examples

## Module purpose

Sockets, TLS and network addresses

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/net/`.

## Primary namespace

`com::srishticpp::net`

## Start here

[`com/example/net/UriUrlDemo.cpp`](com/example/net/UriUrlDemo.cpp) — parsing URLs and URIs (no sockets).

## Examples by capability

### net

Everything this module does; it is small enough to keep flat.

- [`com/example/net/DatagramEchoDemo.cpp`](com/example/net/DatagramEchoDemo.cpp) — a UDP datagram round-trip over loopback.
- [`com/example/net/InetAddressDemo.cpp`](com/example/net/InetAddressDemo.cpp) — inspecting an IP address with InetAddress.
- [`com/example/net/TcpEchoDemo.cpp`](com/example/net/TcpEchoDemo.cpp) — a minimal TCP echo over loopback.
- [`com/example/net/UriUrlDemo.cpp`](com/example/net/UriUrlDemo.cpp) — parsing URLs and URIs (no sockets).

## APIs demonstrated

`Charset`, `DatagramPacket`, `DatagramSocket`, `InetAddress`, `InetSocketAddress`, `InputStream`, `OutputStream`, `ServerSocket`, `Socket`, `StringBuilder`, `Thread`, `URI`, `URL`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target NetUriUrlDemo
../build/net/NetUriUrlDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/net/NetUriUrlDemo` becomes `../build/net/Release/NetUriUrlDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/net/UriUrlDemo.cpp -o NetUriUrlDemo && ./NetUriUrlDemo
```
