# storage examples

## Module purpose

Provider-neutral binary object storage

## Required installation feature

Install the SDK with the `storage` feature selected; these examples are then staged under `<version>/examples/storage/`.

## Primary namespace

`com::srishticpp::storage`

## Start here

[`com/example/storage/BasicDemo.cpp`](com/example/storage/BasicDemo.cpp) — put an object, get it back, using the in-memory provider.

## Examples by capability

### storage

Everything this module does; it is small enough to keep flat.

- [`com/example/storage/BasicDemo.cpp`](com/example/storage/BasicDemo.cpp) — put an object, get it back, using the in-memory provider.

## APIs demonstrated

`InMemoryObjectStorage`, `StorageKey`, `StoredObject`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`io`](../io/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target StorageBasicDemo
../build/storage/StorageBasicDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/storage/StorageBasicDemo` becomes `../build/storage/Release/StorageBasicDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/storage/BasicDemo.cpp -o StorageBasicDemo && ./StorageBasicDemo
```
