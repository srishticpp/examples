# config examples

## Module purpose

Application configuration and layered settings

## Required installation feature

Install the SDK with the `config` feature selected; these examples are then staged under `<version>/examples/config/`.

## Primary namespace

`com::srishticpp::config`

## Start here

[`com/example/config/EnvPlaceholderDemo.cpp`](com/example/config/EnvPlaceholderDemo.cpp) — resolve ${...} placeholders against environment variables.

## Examples by capability

### config

Everything this module does; it is small enough to keep flat.

- [`com/example/config/EnvPlaceholderDemo.cpp`](com/example/config/EnvPlaceholderDemo.cpp) — resolve ${...} placeholders against environment variables.
- [`com/example/config/JsonConfigDemo.cpp`](com/example/config/JsonConfigDemo.cpp) — load application configuration from an in-memory JSON source.
- [`com/example/config/PropertiesDemo.cpp`](com/example/config/PropertiesDemo.cpp) — load configuration from an in-memory Properties source.

### mapper

Read configuration into a typed object instead of by dotted path.

- [`com/example/config/mapper/MapperGuide.cpp`](com/example/config/mapper/MapperGuide.cpp) — Bind a configuration tree onto a reflected settings class.

## APIs demonstrated

`Config`, `ConfigBuilder`, `Files`, `JsonConfigSource`, `Properties`, `PropertiesConfigSource`, `XmlConfigSource`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/), [`xml`](../xml/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ConfigEnvPlaceholderDemo
../build/config/ConfigEnvPlaceholderDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/config/ConfigEnvPlaceholderDemo` becomes `../build/config/Release/ConfigEnvPlaceholderDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/config/EnvPlaceholderDemo.cpp -o ConfigEnvPlaceholderDemo && ./ConfigEnvPlaceholderDemo
```
