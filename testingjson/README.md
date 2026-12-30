# testingjson examples

## Module purpose

Structural JSON and JSON-path assertions

## Required installation feature

Install the SDK with the `testing` feature selected; these examples are then staged under `<version>/examples/testingjson/`.

## Primary namespace

`com::srishticpp::testing::json`

## Start here

[`com/example/testingjson/JsonTestingExample.cpp`](com/example/testingjson/JsonTestingExample.cpp) — Compare JSON documents structurally, ignoring member order.

## Examples by capability

### assertions

Write the assertions themselves.

- [`com/example/testingjson/JsonTestingExample.cpp`](com/example/testingjson/JsonTestingExample.cpp) — Compare JSON documents structurally, ignoring member order.
- [`com/example/testingjson/test_TestingJsonExamples.cpp`](com/example/testingjson/test_TestingJsonExamples.cpp) — Assert on objects, arrays, and JSON paths.
- [`com/example/testingjson/test_TestingJsonAdvancedExamples.cpp`](com/example/testingjson/test_TestingJsonAdvancedExamples.cpp) — Assert on nested documents and report a precise mismatch path.

## APIs demonstrated

`JsonAssertions`

## Dependencies

These examples also use: [`json`](../json/), [`testing`](../testing/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Structural comparison is what makes a JSON assertion stable: member order is not part of the contract, so it is not part of the test.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TestingJsonAssertionsDemo
../build/testingjson/TestingJsonAssertionsDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/testingjson/TestingJsonAssertionsDemo` becomes `../build/testingjson/Release/TestingJsonAssertionsDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/testingjson/test_TestingJsonExamples.cpp`, `com/example/testingjson/test_TestingJsonAdvancedExamples.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/testingjson com/example/testingjson/JsonTestingExample.cpp com/example/testingjson/test_TestingJsonExamples.cpp com/example/testingjson/test_TestingJsonAdvancedExamples.cpp -o TestingJsonAssertionsDemo && ./TestingJsonAssertionsDemo
```
