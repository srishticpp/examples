# textcheck examples

## Module purpose

Spelling, grammar and suggestions from the system checker

## Required installation feature

Install the SDK with the `textcheck` feature selected; these examples are then staged under `<version>/examples/textcheck/`.

## Primary namespace

`com::srishticpp::textcheck`

## Start here

[`com/example/textcheck/CheckingDemo.cpp`](com/example/textcheck/CheckingDemo.cpp) — check a sentence, read the findings, and fall back to a word list where the OS has no checker.

## Examples by capability

### textcheck

Everything this module does; it is small enough to keep flat.

- [`com/example/textcheck/CheckingDemo.cpp`](com/example/textcheck/CheckingDemo.cpp) — check a sentence, read the findings, and fall back to a word list where the OS has no checker.

## APIs demonstrated

`DictionaryTextCheckerProvider`, `TextChecker`, `TextCheckingOptions`, `TextCheckingResult`, `TextIssue`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TextCheckCheckingDemo
../build/textcheck/TextCheckCheckingDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/textcheck/TextCheckCheckingDemo` becomes `../build/textcheck/Release/TextCheckCheckingDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/textcheck/CheckingDemo.cpp -o TextCheckCheckingDemo && ./TextCheckCheckingDemo
```
