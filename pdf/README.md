# pdf examples

## Module purpose

PDF documents, pages, fonts, rendering and text extraction

## Required installation feature

Install the SDK with the `pdf` feature selected; these examples are then staged under `<version>/examples/pdf/`.

## Primary namespace

`com::srishticpp::pdf`

## Start here

[`com/example/pdf/CommentsDemo.cpp`](com/example/pdf/CommentsDemo.cpp) — read the conversation a commented document has with itself.

## Examples by capability

### pdf

Everything this module does; it is small enough to keep flat.

- [`com/example/pdf/CommentsDemo.cpp`](com/example/pdf/CommentsDemo.cpp) — read the conversation a commented document has with itself.
- [`com/example/pdf/RoundTripDemo.cpp`](com/example/pdf/RoundTripDemo.cpp) — write a one-page document, save it, read it back, extract it.

## APIs demonstrated

`PdfArray`, `PdfBoolean`, `PdfDictionary`, `PdfDocument`, `PdfInteger`, `PdfName`, `PdfObject`, `PdfObjectId`, `PdfObjectReference`, `PdfReal`, `PdfStream`, `PdfStreamData`, `PdfString`

## Dependencies

These examples also use: [`collection`](../collection/), [`compute`](../compute/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`image`](../image/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target PdfCommentsDemo
../build/pdf/PdfCommentsDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/pdf/PdfCommentsDemo` becomes `../build/pdf/Release/PdfCommentsDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/pdf/CommentsDemo.cpp -o PdfCommentsDemo && ./PdfCommentsDemo
```
