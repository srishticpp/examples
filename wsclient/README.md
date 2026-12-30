# wsclient examples

## Module purpose

WebSocket client connections and sessions

## Required installation feature

Install the SDK with the `wsclient` feature selected; these examples are then staged under `<version>/examples/wsclient/`.

## Primary namespace

`com::srishticpp::wsclient`

## Start here

[`com/example/wsclient/ConnectDemo.cpp`](com/example/wsclient/ConnectDemo.cpp) — connect to a server, react to events, send a frame.

## Examples by capability

### wsclient

Everything this module does; it is small enough to keep flat.

- [`com/example/wsclient/BackpressureDemo.cpp`](com/example/wsclient/BackpressureDemo.cpp) — bounding the outbound queue (backpressure). _(needs a reachable server)_
- [`com/example/wsclient/CompressionDemo.cpp`](com/example/wsclient/CompressionDemo.cpp) — per-message compression (permessage-deflate). _(needs a reachable server)_
- [`com/example/wsclient/ConnectDemo.cpp`](com/example/wsclient/ConnectDemo.cpp) — connect to a server, react to events, send a frame. _(needs a reachable server)_
- [`com/example/wsclient/ReconnectDemo.cpp`](com/example/wsclient/ReconnectDemo.cpp) — auto-reconnecting client with backoff. _(needs a reachable server)_
- [`com/example/wsclient/TextStreamingDemo.cpp`](com/example/wsclient/TextStreamingDemo.cpp) — stream a single text message in multiple fragments. _(needs a reachable server)_

## APIs demonstrated

`CountDownLatch`, `Duration`, `URI`, `WebSocketClient`, `WebSocketCloseStatus`, `WebSocketListener`, `WebSocketManagedSession`, `WebSocketOutboundQueueOverflowPolicy`, `WebSocketReconnectClient`, `WebSocketReconnectListener`, `WebSocketRequest`, `WebSocketSession`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), `http`, [`io`](../io/), [`lang`](../lang/), [`net`](../net/), [`nio`](../nio/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), `ws`.

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/wsclient/BackpressureDemo.cpp` — needs a reachable server. Reads `WS_URL`.
- `com/example/wsclient/CompressionDemo.cpp` — needs a reachable server. Reads `WS_URL`.
- `com/example/wsclient/ConnectDemo.cpp` — needs a reachable server. Reads `WS_URL`.
- `com/example/wsclient/ReconnectDemo.cpp` — needs a reachable server. Reads `WS_URL`.
- `com/example/wsclient/TextStreamingDemo.cpp` — needs a reachable server. Reads `WS_URL`.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target WebSocketClientConnectDemo
../build/wsclient/WebSocketClientConnectDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/wsclient/WebSocketClientConnectDemo` becomes `../build/wsclient/Release/WebSocketClientConnectDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/wsclient/EchoListener.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/wsclient com/example/wsclient/ConnectDemo.cpp com/example/wsclient/EchoListener.cpp -o WebSocketClientConnectDemo && ./WebSocketClientConnectDemo
```
