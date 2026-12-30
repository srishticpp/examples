# xml examples

## Module purpose

XML parsing, writing and document models

## Required installation feature

Install the SDK with the `xml` feature selected; these examples are then staged under `<version>/examples/xml/`.

## Primary namespace

`com::srishticpp::xml`

## Start here

[`com/example/xml/ParseDemo.cpp`](com/example/xml/ParseDemo.cpp) — parse a document, read its structure, and pretty-print it.

## Examples by capability

### mapper

Bind a document to a class instead of walking it by hand.

- [`com/example/xml/mapper/MapperGuide.cpp`](com/example/xml/mapper/MapperGuide.cpp) — Map XML to and from reflected classes with annotations.

### xml

Everything this module does; it is small enough to keep flat.

- [`com/example/xml/BuildDemo.cpp`](com/example/xml/BuildDemo.cpp) — build an XmlDocument/XmlElement tree by hand and serialize it.
- [`com/example/xml/ParseDemo.cpp`](com/example/xml/ParseDemo.cpp) — parse a document, read its structure, and pretty-print it.

## APIs demonstrated

`ArrayList`, `Date`, `TimeZone`, `Xml`, `XmlDocument`, `XmlElement`, `XmlMapper`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target XmlParseDemo
../build/xml/XmlParseDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/xml/XmlParseDemo` becomes `../build/xml/Release/XmlParseDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/xml/ParseDemo.cpp -o XmlParseDemo && ./XmlParseDemo
```
