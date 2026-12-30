# lang examples

## Module purpose

Core types, strings, memory handles, reflection and processes

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/lang/`.

## Primary namespace

`com::srishticpp::lang`

## Start here

[`com/example/lang/basics/HelloDemo.cpp`](com/example/lang/basics/HelloDemo.cpp) — Minimal Srishti Core program: print a line to standard output.

## Examples by capability

### basics

The everyday types: strings, numbers, objects, errors, absence.

- [`com/example/lang/basics/BoxedPrimitivesDemo.cpp`](com/example/lang/basics/BoxedPrimitivesDemo.cpp) — boxed primitives Integer and Boolean.
- [`com/example/lang/basics/ExceptionsDemo.cpp`](com/example/lang/basics/ExceptionsDemo.cpp) — throwing and catching framework exceptions.
- [`com/example/lang/basics/HelloDemo.cpp`](com/example/lang/basics/HelloDemo.cpp) — Minimal Srishti Core program: print a line to standard output.
- [`com/example/lang/basics/ObjectDemo.cpp`](com/example/lang/basics/ObjectDemo.cpp) — extending DefaultObject for value semantics.
- [`com/example/lang/basics/OptionalDemo.cpp`](com/example/lang/basics/OptionalDemo.cpp) — the Optional container.
- [`com/example/lang/basics/StringBuilderDemo.cpp`](com/example/lang/basics/StringBuilderDemo.cpp) — the mutable StringBuilder.
- [`com/example/lang/basics/StringDemo.cpp`](com/example/lang/basics/StringDemo.cpp) — String value operations.

### numbers

Arbitrary-precision integers and decimals.

- [`com/example/lang/numbers/BigDecimalDemo.cpp`](com/example/lang/numbers/BigDecimalDemo.cpp) — exact decimal arithmetic for money and other decimal data.
- [`com/example/lang/numbers/BigIntegerDemo.cpp`](com/example/lang/numbers/BigIntegerDemo.cpp) — integers with no width limit.

### reflection

Inspect and invoke types at runtime.

- [`com/example/lang/reflection/AnnotationsDemo.cpp`](com/example/lang/reflection/AnnotationsDemo.cpp) — declaring and reading annotations.
- [`com/example/lang/reflection/ConstructorDemo.cpp`](com/example/lang/reflection/ConstructorDemo.cpp) — constructing objects reflectively.
- [`com/example/lang/reflection/FieldAccessDemo.cpp`](com/example/lang/reflection/FieldAccessDemo.cpp) — reading and writing fields reflectively.
- [`com/example/lang/reflection/MetadataDemo.cpp`](com/example/lang/reflection/MetadataDemo.cpp) — Class metadata introspection.
- [`com/example/lang/reflection/MethodInvokeDemo.cpp`](com/example/lang/reflection/MethodInvokeDemo.cpp) — invoking methods reflectively.
- [`com/example/lang/reflection/ReflectionGuide.cpp`](com/example/lang/reflection/ReflectionGuide.cpp) — A tour of the runtime reflection API.

## APIs demonstrated

`Annotation`, `Any`, `BigDecimal`, `BigInteger`, `Boolean`, `Class`, `Constructor`, `EnumConstant`, `Field`, `HashCode`, `IllegalArgumentException`, `Integer`, `MathContext`, `Method`, `Parameter`, `RoundingMode`, `StringBuilder`, `TypeDescriptor`

## Dependencies

This module stands alone.

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target LangHelloDemo
../build/lang/LangHelloDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/lang/LangHelloDemo` becomes `../build/lang/Release/LangHelloDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/lang/basics/HelloDemo.cpp -o LangHelloDemo && ./LangHelloDemo
```
