# csv examples

## Module purpose

Streaming CSV parsing and printing

## Required installation feature

Install the SDK with the `csv` feature selected; these examples are then staged under `<version>/examples/csv/`.

## Primary namespace

`com::srishticpp::csv`

## Start here

[`com/example/csv/StreamingDemo.cpp`](com/example/csv/StreamingDemo.cpp) — parse named columns and print a new RFC 4180 document.

## Examples by capability

### csv

Everything this module does; it is small enough to keep flat.

- [`com/example/csv/StreamingDemo.cpp`](com/example/csv/StreamingDemo.cpp) — parse named columns and print a new RFC 4180 document.

## APIs demonstrated

`CsvFormat`, `CsvParser`, `CsvPrinter`, `StringWriter`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target CsvStreamingDemo
../build/csv/CsvStreamingDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/csv/CsvStreamingDemo` becomes `../build/csv/Release/CsvStreamingDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/csv/StreamingDemo.cpp -o CsvStreamingDemo && ./CsvStreamingDemo
```
