# image examples

## Module purpose

Immutable images, pixel formats, codecs and transformations

## Required installation feature

Install the SDK with the `image` feature selected; these examples are then staged under `<version>/examples/image/`.

## Primary namespace

`com::srishticpp::image`

## Start here

[`com/example/image/ImageDemo.cpp`](com/example/image/ImageDemo.cpp) — decode an image, inspect it, transform it, and encode it back.

## Examples by capability

### image

Everything this module does; it is small enough to keep flat.

- [`com/example/image/ImageDemo.cpp`](com/example/image/ImageDemo.cpp) — decode an image, inspect it, transform it, and encode it back.

### barcode

QR codes, Code 128 and EAN-13: written to images and read back from them, the module's own code throughout.

- [`com/example/image/barcode/BarcodeDemo.cpp`](com/example/image/barcode/BarcodeDemo.cpp) — write a QR code, a Code 128 and an EAN-13 to PNG files, then find and read each back, one upside down.

## APIs demonstrated

`BarcodeEncoder`, `BarcodeMatrix`, `BarcodeReader`, `BarcodeResult`, `Color`, `Image`, `ImageIO`, `ImageInfo`, `ImageProcessor`, `PixelFormat`, `QrErrorCorrection`

## Dependencies

These examples also use: [`collection`](../collection/), [`compute`](../compute/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ImageDemo
../build/image/ImageDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/image/ImageDemo` becomes `../build/image/Release/ImageDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/image/ImageDemo.cpp -o ImageDemo && ./ImageDemo
```
