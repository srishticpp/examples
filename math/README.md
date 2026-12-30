# math examples

## Module purpose

Portable mathematics, numerical algorithms and geometry

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/math/`.

## Primary namespace

`com::srishticpp::math`

## Start here

[`com/example/math/ArrayMathDemo.cpp`](com/example/math/ArrayMathDemo.cpp) — element-wise arithmetic and distances over numeric arrays.

## Examples by capability

### math

Everything this module does; it is small enough to keep flat.

- [`com/example/math/ArrayMathDemo.cpp`](com/example/math/ArrayMathDemo.cpp) — element-wise arithmetic and distances over numeric arrays.

## APIs demonstrated

`ArrayMath`

## Dependencies

These examples also use: [`lang`](../lang/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Scalar mathematics only: fractions, complex numbers, and small-array arithmetic. Reach for the `compute` module when the data is large enough to want a backend.

The arbitrary-precision BigInteger, BigDecimal, MathContext and RoundingMode are lang classes; their examples are under examples/lang.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target MathArrayMathDemo
../build/math/MathArrayMathDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/math/MathArrayMathDemo` becomes `../build/math/Release/MathArrayMathDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/math/ArrayMathDemo.cpp -o MathArrayMathDemo && ./MathArrayMathDemo
```
