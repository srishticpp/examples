# log examples

## Module purpose

Loggers, handlers, formatters and configuration

## Required installation feature

Install the SDK with the `logger` feature selected; these examples are then staged under `<version>/examples/log/`.

## Primary namespace

`com::srishticpp::log`

## Start here

[`com/example/log/ConsoleDemo.cpp`](com/example/log/ConsoleDemo.cpp) — the named-logger basics.

## Examples by capability

### log

Everything this module does; it is small enough to keep flat.

- [`com/example/log/ConsoleDemo.cpp`](com/example/log/ConsoleDemo.cpp) — the named-logger basics.
- [`com/example/log/CustomHandlerDemo.cpp`](com/example/log/CustomHandlerDemo.cpp) — writing your own sink by subclassing LogHandler.
- [`com/example/log/FileHandlerDemo.cpp`](com/example/log/FileHandlerDemo.cpp) — writing records to a file with FileHandler.
- [`com/example/log/JsonFormatterDemo.cpp`](com/example/log/JsonFormatterDemo.cpp) — structured JSON output with JsonFormatter.

## APIs demonstrated

`DynamicArray`, `File`, `FileHandler`, `Files`, `Instant`, `JsonFormatter`, `LogHandler`, `LogLevel`, `LogManager`, `LogRecord`, `Logger`, `LoggerFactory`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target LogConsoleDemo
../build/log/LogConsoleDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/log/LogConsoleDemo` becomes `../build/log/Release/LogConsoleDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/log/ConsoleDemo.cpp -o LogConsoleDemo && ./LogConsoleDemo
```
