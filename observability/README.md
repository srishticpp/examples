# observability examples

## Module purpose

Metrics, tracing, health and exporters

## Required installation feature

Install the SDK with the `observability` feature selected; these examples are then staged under `<version>/examples/observability/`.

## Primary namespace

`com::srishticpp::observability`

## Start here

[`com/example/observability/HealthDemo.cpp`](com/example/observability/HealthDemo.cpp) — report whether the application is healthy.

## Examples by capability

### observability

Everything this module does; it is small enough to keep flat.

- [`com/example/observability/HealthDemo.cpp`](com/example/observability/HealthDemo.cpp) — report whether the application is healthy.
- [`com/example/observability/MetricsDemo.cpp`](com/example/observability/MetricsDemo.cpp) — count, gauge, and time what your application does.

## APIs demonstrated

`Counter`, `Duration`, `Gauge`, `Health`, `HealthIndicator`, `HealthRegistry`, `MeterRegistry`, `Tag`, `Tags`, `Timer`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

In-process and deterministic: no collector, no agent, no network.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ObservabilityHealthDemo
../build/observability/ObservabilityHealthDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/observability/ObservabilityHealthDemo` becomes `../build/observability/Release/ObservabilityHealthDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/observability/DatabaseIndicator.cpp`, `com/example/observability/PaymentGatewayIndicator.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/observability com/example/observability/HealthDemo.cpp com/example/observability/DatabaseIndicator.cpp com/example/observability/PaymentGatewayIndicator.cpp -o ObservabilityHealthDemo && ./ObservabilityHealthDemo
```
