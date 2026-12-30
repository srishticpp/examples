# compute examples

## Module purpose

Typed vectors, matrices, tensors and portable computation

## Required installation feature

Install the SDK with the `compute` feature selected; these examples are then staged under `<version>/examples/compute/`.

## Primary namespace

`com::srishticpp::compute`

## Start here

[`com/example/compute/MatrixDemo.cpp`](com/example/compute/MatrixDemo.cpp) — matrices, multiplication, and transposition.

## Examples by capability

### compute

Everything this module does; it is small enough to keep flat.

- [`com/example/compute/MatrixDemo.cpp`](com/example/compute/MatrixDemo.cpp) — matrices, multiplication, and transposition.
- [`com/example/compute/ReductionDemo.cpp`](com/example/compute/ReductionDemo.cpp) — reduce a container to a scalar or along an axis.
- [`com/example/compute/TensorDemo.cpp`](com/example/compute/TensorDemo.cpp) — n-dimensional tensors, transposition, and broadcasting.
- [`com/example/compute/VectorDemo.cpp`](com/example/compute/VectorDemo.cpp) — typed vectors and element-wise arithmetic.

## APIs demonstrated

`Matrix`, `ReducedDimensions`, `Tensor`, `Vector`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ComputeMatrixDemo
../build/compute/ComputeMatrixDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/compute/ComputeMatrixDemo` becomes `../build/compute/Release/ComputeMatrixDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/compute/MatrixDemo.cpp -o ComputeMatrixDemo && ./ComputeMatrixDemo
```
