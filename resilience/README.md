# resilience examples

## Module purpose

Circuit breakers, retries, rate limits and bulkheads

## Required installation feature

Install the SDK with the `resilience` feature selected; these examples are then staged under `<version>/examples/resilience/`.

## Primary namespace

`com::srishticpp::resilience`

## Start here

[`com/example/resilience/RetryDemo.cpp`](com/example/resilience/RetryDemo.cpp) — retry a failing call with exponential backoff.

## Examples by capability

### resilience

Everything this module does; it is small enough to keep flat.

- [`com/example/resilience/CircuitBreakerDemo.cpp`](com/example/resilience/CircuitBreakerDemo.cpp) — stop calling a service that is already failing.
- [`com/example/resilience/RateLimiterDemo.cpp`](com/example/resilience/RateLimiterDemo.cpp) — cap how often something may happen.
- [`com/example/resilience/RetryDemo.cpp`](com/example/resilience/RetryDemo.cpp) — retry a failing call with exponential backoff.

## APIs demonstrated

`CircuitBreaker`, `CircuitBreakerConfig`, `CircuitBreakerOpenException`, `CircuitBreakerState`, `Duration`, `ExponentialBackoff`, `Function`, `IllegalArgumentException`, `IllegalStateException`, `Integer`, `RateLimitExceededException`, `RateLimiter`, `RetryPolicy`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`event`](../event/), [`lang`](../lang/), [`time`](../time/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Policies are declared once and then wrap any callable, so the policy and the business logic stay separate.

Retry only what is transient. `ignore<E>()` exists so that a programming error is not retried three more times.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ResilienceRetryDemo
../build/resilience/ResilienceRetryDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/resilience/ResilienceRetryDemo` becomes `../build/resilience/Release/ResilienceRetryDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/resilience/RetryDemo.cpp -o ResilienceRetryDemo && ./ResilienceRetryDemo
```
