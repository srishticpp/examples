# cache examples

## Module purpose

Temporary object caching in the JCache style

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/cache/`.

## Primary namespace

`com::srishticpp::cache`

## Start here

[`com/example/cache/BasicCacheDemo.cpp`](com/example/cache/BasicCacheDemo.cpp) — create a named cache and store values in it.

## Examples by capability

### cache

Everything this module does; it is small enough to keep flat.

- [`com/example/cache/BasicCacheDemo.cpp`](com/example/cache/BasicCacheDemo.cpp) — create a named cache and store values in it.

## APIs demonstrated

`Cache`, `CacheManager`, `Caching`, `CachingProvider`, `Integer`, `MutableConfiguration`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

The API follows JCache (JSR-107), so application code written against it runs unchanged over an in-process or a distributed provider.

A `const SafePointer<CacheManager>` or `const SafePointer<Cache>` will not compile against put()/remove()/destroyCache(): those mutate, so the handle must be non-const.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target CacheBasicCacheDemo
../build/cache/CacheBasicCacheDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/cache/CacheBasicCacheDemo` becomes `../build/cache/Release/CacheBasicCacheDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/cache/BasicCacheDemo.cpp -o CacheBasicCacheDemo && ./CacheBasicCacheDemo
```
