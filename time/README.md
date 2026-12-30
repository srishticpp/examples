# time examples

## Module purpose

Dates, times, durations, time zones and formatting

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/time/`.

## Primary namespace

`com::srishticpp::time`

## Start here

[`com/example/time/InstantDemo.cpp`](com/example/time/InstantDemo.cpp) — instants on the UTC timeline.

## Examples by capability

### time

Everything this module does; it is small enough to keep flat.

- [`com/example/time/DurationDemo.cpp`](com/example/time/DurationDemo.cpp) — amounts of elapsed time.
- [`com/example/time/InstantDemo.cpp`](com/example/time/InstantDemo.cpp) — instants on the UTC timeline.
- [`com/example/time/SimpleDateFormatDemo.cpp`](com/example/time/SimpleDateFormatDemo.cpp) — pattern-based date formatting and parsing.
- [`com/example/time/StopwatchDemo.cpp`](com/example/time/StopwatchDemo.cpp) — measuring elapsed monotonic time.

## APIs demonstrated

`Date`, `Duration`, `Instant`, `SimpleDateFormat`, `Stopwatch`, `TimeZone`

## Dependencies

These examples also use: [`lang`](../lang/), [`unicode`](../unicode/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TimeInstantDemo
../build/time/TimeInstantDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/time/TimeInstantDemo` becomes `../build/time/Release/TimeInstantDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/time/InstantDemo.cpp -o TimeInstantDemo && ./TimeInstantDemo
```
