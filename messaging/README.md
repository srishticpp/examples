# messaging examples

## Module purpose

Broker-neutral typed messaging between processes

## Required installation feature

Install the SDK with the `messaging` feature selected; these examples are then staged under `<version>/examples/messaging/`.

## Primary namespace

`com::srishticpp::messaging`

## Start here

[`com/example/messaging/MessageModelDemo.cpp`](com/example/messaging/MessageModelDemo.cpp) — build a typed message the way a broker adapter expects it.

## Examples by capability

### messaging

Everything this module does; it is small enough to keep flat.

- [`com/example/messaging/MessageModelDemo.cpp`](com/example/messaging/MessageModelDemo.cpp) — build a typed message the way a broker adapter expects it.

## APIs demonstrated

`DeliveryMode`, `Duration`, `Message`, `MessageHeaders`, `Queue`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`event`](../event/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`observability`](../observability/), [`resilience`](../resilience/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Contracts only: the module ships no broker, so these examples stay in the message model and need nothing running.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target MessagingMessageModelDemo
../build/messaging/MessagingMessageModelDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/messaging/MessagingMessageModelDemo` becomes `../build/messaging/Release/MessagingMessageModelDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/messaging/MessageModelDemo.cpp -o MessagingMessageModelDemo && ./MessagingMessageModelDemo
```
