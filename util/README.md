# util examples

## Module purpose

Properties, resource bundles and general-purpose utilities

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/util/`.

## Primary namespace

`com::srishticpp::util`

## Start here

[`com/example/util/Base64Demo.cpp`](com/example/util/Base64Demo.cpp) — Base64 binary-to-text encoding.

## Examples by capability

### util

Everything this module does; it is small enough to keep flat.

- [`com/example/util/Base64Demo.cpp`](com/example/util/Base64Demo.cpp) — Base64 binary-to-text encoding.
- [`com/example/util/RandomDemo.cpp`](com/example/util/RandomDemo.cpp) — seeded pseudo-random numbers.
- [`com/example/util/StringJoinerDemo.cpp`](com/example/util/StringJoinerDemo.cpp) — building delimited strings.
- [`com/example/util/UuidDemo.cpp`](com/example/util/UuidDemo.cpp) — universally unique identifiers.

## APIs demonstrated

`Base64`, `Random`, `StringJoiner`, `UUID`

## Dependencies

These examples also use: [`lang`](../lang/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target UtilBase64Demo
../build/util/UtilBase64Demo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/util/UtilBase64Demo` becomes `../build/util/Release/UtilBase64Demo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/util/Base64Demo.cpp -o UtilBase64Demo && ./UtilBase64Demo
```
