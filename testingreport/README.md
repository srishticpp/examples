# testingreport examples

## Module purpose

Console, JUnit XML and JSON test reports

## Required installation feature

Install the SDK with the `testing` feature selected; these examples are then staged under `<version>/examples/testingreport/`.

## Primary namespace

`com::srishticpp::testing::report`

## Start here

[`com/example/testingreport/ReportingExample.cpp`](com/example/testingreport/ReportingExample.cpp) — Produce a JUnit XML report a CI server can ingest.

## Examples by capability

### reports

Emit a report a CI server can read.

- [`com/example/testingreport/ReportingExample.cpp`](com/example/testingreport/ReportingExample.cpp) — Produce a JUnit XML report a CI server can ingest.
- [`com/example/testingreport/test_TestingReportExamples.cpp`](com/example/testingreport/test_TestingReportExamples.cpp) — Check the generated report's structure.
- [`com/example/testingreport/test_TestingReportAdvancedExamples.cpp`](com/example/testingreport/test_TestingReportAdvancedExamples.cpp) — Report failures, skips, and timings.

## APIs demonstrated

`ConsoleTestReporter`, `JUnitXmlTestReporter`, `JsonTestReporter`, `TestDescriptor`

## Dependencies

These examples also use: [`json`](../json/), [`testing`](../testing/), [`xml`](../xml/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

The report format is the machine boundary between the test run and CI, so it is asserted on rather than eyeballed.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TestingReportDemo
../build/testingreport/TestingReportDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/testingreport/TestingReportDemo` becomes `../build/testingreport/Release/TestingReportDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/testingreport/test_TestingReportExamples.cpp`, `com/example/testingreport/test_TestingReportAdvancedExamples.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/testingreport com/example/testingreport/ReportingExample.cpp com/example/testingreport/test_TestingReportExamples.cpp com/example/testingreport/test_TestingReportAdvancedExamples.cpp -o TestingReportDemo && ./TestingReportDemo
```
