# unicode examples

## Module purpose

Unicode text processing, locales and internationalization

## Required installation feature

Install the SDK with the `unicode` feature selected; these examples are then staged under `<version>/examples/unicode/`.

## Primary namespace

`com::srishticpp::unicode`

## Start here

[`com/example/unicode/BreakIteratorDemo.cpp`](com/example/unicode/BreakIteratorDemo.cpp) — text segmentation with BreakIterator.

## Examples by capability

### unicode

Everything this module does; it is small enough to keep flat.

- [`com/example/unicode/BreakIteratorDemo.cpp`](com/example/unicode/BreakIteratorDemo.cpp) — text segmentation with BreakIterator.
- [`com/example/unicode/CaseMapDemo.cpp`](com/example/unicode/CaseMapDemo.cpp) — case mapping (toUpper / toLower / toTitle).
- [`com/example/unicode/CollatorDemo.cpp`](com/example/unicode/CollatorDemo.cpp) — locale-aware ordering with Collator.
- [`com/example/unicode/NormalizeDemo.cpp`](com/example/unicode/NormalizeDemo.cpp) — normalization (NFC / NFD).
- [`com/example/unicode/UnicodeNumberDemo.cpp`](com/example/unicode/UnicodeNumberDemo.cpp) — parsing and printing numbers in any decimal digit set with UnicodeNumber.

## APIs demonstrated

`BigDecimal`, `BigInteger`, `BoundaryKind`, `BreakIterator`, `CaseMapper`, `Collator`, `MathContext`, `Normalizer`, `UnicodeNumber`

## Dependencies

These examples also use: [`lang`](../lang/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target UnicodeBreakIteratorDemo
../build/unicode/UnicodeBreakIteratorDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/unicode/UnicodeBreakIteratorDemo` becomes `../build/unicode/Release/UnicodeBreakIteratorDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/unicode/BreakIteratorDemo.cpp -o UnicodeBreakIteratorDemo && ./UnicodeBreakIteratorDemo
```
