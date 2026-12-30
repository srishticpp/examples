# testing examples

## Module purpose

Assertions, fixtures, registration and test execution

## Required installation feature

Install the SDK with the `testing` feature selected; these examples are then staged under `<version>/examples/testing/`.

## Primary namespace

`com::srishticpp::testing`

## Start here

[`com/example/testing/BasicTestingExample.cpp`](com/example/testing/BasicTestingExample.cpp) — The assertion, expectation, and assumption vocabulary.

## Examples by capability

### assertions

Write the assertions themselves.

- [`com/example/testing/BasicTestingExample.cpp`](com/example/testing/BasicTestingExample.cpp) — The assertion, expectation, and assumption vocabulary.
- [`com/example/testing/test_TestingCoreExamples.cpp`](com/example/testing/test_TestingCoreExamples.cpp) — Registering tests and fixtures with SRISHTI_TEST and SRISHTI_TEST_F.
- [`com/example/testing/test_TestingCoreAdvancedExamples.cpp`](com/example/testing/test_TestingCoreAdvancedExamples.cpp) — Parameterized tests, exception assertions, and skipped tests.

## APIs demonstrated

`Assertions`, `Assumptions`, `Expectations`, `TestFixture`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

A test executable is its own example: the SRISHTI_TEST cases both exercise the API and document it.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TestingAssertionsDemo
../build/testing/TestingAssertionsDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/testing/TestingAssertionsDemo` becomes `../build/testing/Release/TestingAssertionsDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/testing/test_TestingCoreExamples.cpp`, `com/example/testing/test_TestingCoreAdvancedExamples.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/testing com/example/testing/BasicTestingExample.cpp com/example/testing/test_TestingCoreExamples.cpp com/example/testing/test_TestingCoreAdvancedExamples.cpp -o TestingAssertionsDemo && ./TestingAssertionsDemo
```
