# nio examples

## Module purpose

File and socket channels

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/nio/`.

## Primary namespace

`com::srishticpp::nio`

## Start here

[`com/example/nio/FileChannelDemo.cpp`](com/example/nio/FileChannelDemo.cpp) — read and write a file through a channel.

## Examples by capability

### nio

Everything this module does; it is small enough to keep flat.

- [`com/example/nio/FileChannelDemo.cpp`](com/example/nio/FileChannelDemo.cpp) — read and write a file through a channel.

## APIs demonstrated

`ByteBuffer`, `File`, `FileChannel`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`crypto`](../crypto/), [`io`](../io/), [`lang`](../lang/), [`net`](../net/), [`time`](../time/), [`unicode`](../unicode/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

The buffer classes (ByteBuffer and friends) are owned and linked by the `io` module even though they live in the nio namespace, so their examples are under [`io`](../io/). `nio` owns the channels.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target NioFileChannelDemo
../build/nio/NioFileChannelDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/nio/NioFileChannelDemo` becomes `../build/nio/Release/NioFileChannelDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/nio/FileChannelDemo.cpp -o NioFileChannelDemo && ./NioFileChannelDemo
```
