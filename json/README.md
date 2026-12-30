# json examples

## Module purpose

JSON parsing, writing and object mapping

## Required installation feature

Install the SDK with the `json` feature selected; these examples are then staged under `<version>/examples/json/`.

## Primary namespace

`com::srishticpp::json`

## Start here

[`com/example/json/ParseDemo.cpp`](com/example/json/ParseDemo.cpp) — parse a document, read a field, and pretty-print it.

## Examples by capability

### json

Everything this module does; it is small enough to keep flat.

- [`com/example/json/BuildDemo.cpp`](com/example/json/BuildDemo.cpp) — build a JSON document programmatically and stringify it.
- [`com/example/json/ParseDemo.cpp`](com/example/json/ParseDemo.cpp) — parse a document, read a field, and pretty-print it.

### mapper

Bind a document to a class instead of walking it by hand.

- [`com/example/json/mapper/MapperGuide.cpp`](com/example/json/mapper/MapperGuide.cpp) — Map JSON to and from reflected classes with annotations.

## APIs demonstrated

`ArrayList`, `Date`, `Json`, `JsonArray`, `JsonElement`, `JsonMapper`, `JsonObject`, `TimeZone`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target JsonParseDemo
../build/json/JsonParseDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/json/JsonParseDemo` becomes `../build/json/Release/JsonParseDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/json/ParseDemo.cpp -o JsonParseDemo && ./JsonParseDemo
```
