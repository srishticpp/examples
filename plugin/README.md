# plugin examples

## Module purpose

Plugin hosting, lifecycle and service registry

## Required installation feature

Install the SDK with the `plugin` feature selected; these examples are then staged under `<version>/examples/plugin/`.

## Primary namespace

`com::srishticpp::plugin`

## Start here

[`com/example/plugin/PluginPaymentDemo.cpp`](com/example/plugin/PluginPaymentDemo.cpp) — host an application that extends itself with static plugins.

## Examples by capability

### plugin

Everything this module does; it is small enough to keep flat.

- [`com/example/plugin/PluginDynamicHostDemo.cpp`](com/example/plugin/PluginDynamicHostDemo.cpp) — host a separately built plugin shared library.
- [`com/example/plugin/PluginPaymentDemo.cpp`](com/example/plugin/PluginPaymentDemo.cpp) — host an application that extends itself with static plugins.

## APIs demonstrated

`Config`, `File`, `Files`, `Json`, `JsonArray`, `JsonObject`, `Plugin`, `PluginContext`, `PluginDescriptorBuilder`, `PluginEvent`, `PluginEventListener`, `PluginManager`, `PluginState`, `SrishtiVersion`, `Workflow`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`config`](../config/), [`context`](../context/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`log`](../log/), [`time`](../time/), [`util`](../util/), [`workflow`](../workflow/), [`xml`](../xml/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

`PluginPaymentDemo` is the static-plugin path and builds everywhere. `PluginDynamicHostDemo` loads a real dynamic plugin over the pure-C ABI, which iOS forbids, so it is desktop and Android only. The CMake project builds the plugin (`dynamic/EchoPlugin.c`) and tells the demo where it landed. Compiled on its own, the demo looks in its working directory for `srishti-echo-plugin.dylib` (`.so` on Linux, `.dll` on Windows), so build the plugin under that name with any C compiler and run the demo from that directory:

Set `SRISHTI_SDK` to the root reported by `srishti sdk info` before these commands. In a Windows developer command prompt, set the variable with `set "SRISHTI_SDK=<reported root>"`.

```sh
# macOS
cc -shared -fPIC -I"$SRISHTI_SDK/include" dynamic/EchoPlugin.c \
   -o srishti-echo-plugin.dylib
# Linux
cc -shared -fPIC -I"$SRISHTI_SDK/include" dynamic/EchoPlugin.c \
   -o srishti-echo-plugin.so
# Windows (Developer Command Prompt)
cl /LD /I "%SRISHTI_SDK%\include" dynamic\EchoPlugin.c /Fe:srishti-echo-plugin.dll

srishtic -I. com/example/plugin/PluginDynamicHostDemo.cpp \
   com/example/plugin/DynamicEventPrinter.cpp -o PluginDynamicHostDemo && ./PluginDynamicHostDemo
```

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target PluginPaymentDemo
../build/plugin/PluginPaymentDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/plugin/PluginPaymentDemo` becomes `../build/plugin/Release/PluginPaymentDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/plugin/PaymentProvider.cpp`, `com/example/plugin/ReserveStockStep.cpp`, `com/example/plugin/InventoryPlugin.cpp`, `com/example/plugin/StripeProvider.cpp`, `com/example/plugin/ChargeCardStep.cpp`, `com/example/plugin/StripePaymentPlugin.cpp`, `com/example/plugin/EventPrinter.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/plugin com/example/plugin/PluginPaymentDemo.cpp com/example/plugin/PaymentProvider.cpp com/example/plugin/ReserveStockStep.cpp com/example/plugin/InventoryPlugin.cpp com/example/plugin/StripeProvider.cpp com/example/plugin/ChargeCardStep.cpp com/example/plugin/StripePaymentPlugin.cpp com/example/plugin/EventPrinter.cpp -o PluginPaymentDemo && ./PluginPaymentDemo
```
