# testingcli examples

## Module purpose

Test entry point, filtering and command-line execution

## Required installation feature

Install the SDK with the `testing` feature selected; these examples are then staged under `<version>/examples/testingcli/`.

## Primary namespace

`com::srishticpp::testing::cli`

## Start here

[`com/example/testingcli/CliTestingExample.cpp`](com/example/testingcli/CliTestingExample.cpp) — Run a command-line program and capture its output.

## Examples by capability

### commands

Drive a command-line program and assert on what it did.

- [`com/example/testingcli/CliTestingExample.cpp`](com/example/testingcli/CliTestingExample.cpp) — Run a command-line program and capture its output.
- [`com/example/testingcli/test_TestingCliExamples.cpp`](com/example/testingcli/test_TestingCliExamples.cpp) — Assert on exit status, stdout, and stderr.
- [`com/example/testingcli/test_TestingCliAdvancedExamples.cpp`](com/example/testingcli/test_TestingCliAdvancedExamples.cpp) — Pass arguments and environment, and assert on a failing exit status.

## APIs demonstrated

`Assertions`, `TestCommandLineRunner`

## Dependencies

These examples also use: [`io`](../io/), [`testing`](../testing/), [`testingreport`](../testingreport/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

The program under test runs as a real child process, so what is asserted is what a user would see.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TestingCliDemo
../build/testingcli/TestingCliDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/testingcli/TestingCliDemo` becomes `../build/testingcli/Release/TestingCliDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/testingcli/test_TestingCliExamples.cpp`, `com/example/testingcli/test_TestingCliAdvancedExamples.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/testingcli com/example/testingcli/CliTestingExample.cpp com/example/testingcli/test_TestingCliExamples.cpp com/example/testingcli/test_TestingCliAdvancedExamples.cpp -o TestingCliDemo && ./TestingCliDemo
```
