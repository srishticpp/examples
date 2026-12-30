# testinghttp examples

## Module purpose

In-process and live HTTP application testing

## Required installation feature

Install the SDK with the `testing` feature selected; these examples are then staged under `<version>/examples/testinghttp/`.

## Primary namespace

`com::srishticpp::testing::http`

## Start here

[`com/example/testinghttp/HttpTestingExample.cpp`](com/example/testinghttp/HttpTestingExample.cpp) — Stand up a handler in process and issue requests against it.

## Examples by capability

### requests

Issue HTTP requests against a handler and assert on the response.

- [`com/example/testinghttp/HttpTestingExample.cpp`](com/example/testinghttp/HttpTestingExample.cpp) — Stand up a handler in process and issue requests against it.
- [`com/example/testinghttp/test_TestingHttpExamples.cpp`](com/example/testinghttp/test_TestingHttpExamples.cpp) — Assert on status, headers, and body.
- [`com/example/testinghttp/test_TestingHttpAdvancedExamples.cpp`](com/example/testinghttp/test_TestingHttpAdvancedExamples.cpp) — Test JSON endpoints, error responses, and redirects.

## APIs demonstrated

`Assertions`, `HttpAssertions`, `HttpServerBuilder`, `HttpTestClient`, `LiveHttpServer`

## Dependencies

These examples also use: `http`, [`httpclient`](../httpclient/), [`httpserver`](../httpserver/), [`testing`](../testing/), [`testingjson`](../testingjson/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

In-process testing binds no fixed port and starts no external server, so the tests stay parallel-safe and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TestingHttpDemo
../build/testinghttp/TestingHttpDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/testinghttp/TestingHttpDemo` becomes `../build/testinghttp/Release/TestingHttpDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/testinghttp/ExampleHttpHandler.cpp`, `com/example/testinghttp/test_TestingHttpExamples.cpp`, `com/example/testinghttp/test_TestingHttpAdvancedExamples.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/testinghttp com/example/testinghttp/HttpTestingExample.cpp com/example/testinghttp/ExampleHttpHandler.cpp com/example/testinghttp/test_TestingHttpExamples.cpp com/example/testinghttp/test_TestingHttpAdvancedExamples.cpp -o TestingHttpDemo && ./TestingHttpDemo
```
