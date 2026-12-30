# event examples

## Module purpose

Typed in-process application events

## Required installation feature

Install the SDK with the `event` feature selected; these examples are then staged under `<version>/examples/event/`.

## Primary namespace

`com::srishticpp::event`

## Start here

[`com/example/event/PublishSubscribeDemo.cpp`](com/example/event/PublishSubscribeDemo.cpp) — publish a typed event and receive it on a subscriber.

## Examples by capability

### event

Everything this module does; it is small enough to keep flat.

- [`com/example/event/AsyncPublishDemo.cpp`](com/example/event/AsyncPublishDemo.cpp) — publish without blocking the calling thread.
- [`com/example/event/ErrorHandlingDemo.cpp`](com/example/event/ErrorHandlingDemo.cpp) — one failing listener must not stop the others.
- [`com/example/event/FilteredSubscriptionDemo.cpp`](com/example/event/FilteredSubscriptionDemo.cpp) — deliver only the events a listener actually cares about.
- [`com/example/event/ListenerPriorityDemo.cpp`](com/example/event/ListenerPriorityDemo.cpp) — control the order listeners run in for one event type.
- [`com/example/event/PublishSubscribeDemo.cpp`](com/example/event/PublishSubscribeDemo.cpp) — publish a typed event and receive it on a subscriber.

## APIs demonstrated

`Event`, `EventBus`, `EventDispatchResult`, `EventErrorHandler`, `EventSubscription`, `Function`, `IllegalStateException`, `ListenerPriority`, `ThreadPoolExecutor`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Delivery is local and transient: there is no transport, persistence, retry, or backpressure. Every example is self-contained and needs no broker.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target EventPublishSubscribeDemo
../build/event/EventPublishSubscribeDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/event/EventPublishSubscribeDemo` becomes `../build/event/Release/EventPublishSubscribeDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/event/OrderCreated.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/event com/example/event/PublishSubscribeDemo.cpp com/example/event/OrderCreated.cpp -o EventPublishSubscribeDemo && ./EventPublishSubscribeDemo
```
