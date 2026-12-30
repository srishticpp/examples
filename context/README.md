# context examples

## Module purpose

Application context, dependency injection and bean lifecycles

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/context/`.

## Primary namespace

`com::srishticpp::context`

## Start here

[`com/example/context/BeanLifecycleDemo.cpp`](com/example/context/BeanLifecycleDemo.cpp) — initialize and dispose beans with the container.

## Examples by capability

### context

Everything this module does; it is small enough to keep flat.

- [`com/example/context/BeanLifecycleDemo.cpp`](com/example/context/BeanLifecycleDemo.cpp) — initialize and dispose beans with the container.
- [`com/example/context/DependencyInjectionDemo.cpp`](com/example/context/DependencyInjectionDemo.cpp) — let the container construct your object graph.

## APIs demonstrated

`ApplicationContext`, `ApplicationContextBuilder`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

Bean dependencies are declared in constructors and read through reflection (SR_CLASS/SR_CONSTRUCTOR), so there is no separate wiring file to keep in step.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ContextBeanLifecycleDemo
../build/context/ContextBeanLifecycleDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/context/ContextBeanLifecycleDemo` becomes `../build/context/Release/ContextBeanLifecycleDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/context/Connection.cpp`, `com/example/context/Connection.reflect.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/context com/example/context/BeanLifecycleDemo.cpp com/example/context/Connection.cpp com/example/context/Connection.reflect.cpp -o ContextBeanLifecycleDemo && ./ContextBeanLifecycleDemo
```
