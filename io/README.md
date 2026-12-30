# io examples

## Module purpose

Files, streams and compression

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/io/`.

## Primary namespace

`com::srishticpp::io`

## Start here

[`com/example/io/files/FileReadWriteDemo.cpp`](com/example/io/files/FileReadWriteDemo.cpp) — round-tripping text through a filesystem file.

## Examples by capability

### archive

Read and write ZIP and TAR archives.

- [`com/example/io/archive/TarArchiveDemo.cpp`](com/example/io/archive/TarArchiveDemo.cpp) — create, inspect and extract TAR archives.
- [`com/example/io/archive/ZipArchiveDemo.cpp`](com/example/io/archive/ZipArchiveDemo.cpp) — create, inspect and extract a ZIP archive.

### buffers

Fill a buffer, flip it, drain it -- the cursor discipline every channel read and write depends on.

- [`com/example/io/buffers/ByteBufferDemo.cpp`](com/example/io/buffers/ByteBufferDemo.cpp) — a ByteBuffer is a cursor over bytes, not a byte array.

### compression

Compress and decompress a stream.

- [`com/example/io/compression/CompressionDemo.cpp`](com/example/io/compression/CompressionDemo.cpp) — deflate round-trip.

### files

Read and write files on disk.

- [`com/example/io/files/FileReadWriteDemo.cpp`](com/example/io/files/FileReadWriteDemo.cpp) — round-tripping text through a filesystem file.

### streams

Read and write byte and character streams.

- [`com/example/io/streams/BufferedStreamsDemo.cpp`](com/example/io/streams/BufferedStreamsDemo.cpp) — buffered character streams.
- [`com/example/io/streams/StringStreamsDemo.cpp`](com/example/io/streams/StringStreamsDemo.cpp) — in-memory streams and writers.

## APIs demonstrated

`BufferedReader`, `BufferedWriter`, `ByteArrayOutputStream`, `ByteBuffer`, `Deflater`, `File`, `FileReader`, `FileWriter`, `Files`, `Inflater`, `StringReader`, `StringWriter`, `Tar`, `TarFile`, `TarOutputStream`, `Zip`, `ZipFile`, `ZipOutputStream`

## Dependencies

These examples also use: [`lang`](../lang/), [`time`](../time/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Notes

ByteBuffer and its friends live in the `nio` namespace but are owned and linked by this module, which is why their example is here. The channel classes are in [`nio`](../nio/).

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target IoFileReadWriteDemo
../build/io/IoFileReadWriteDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/io/IoFileReadWriteDemo` becomes `../build/io/Release/IoFileReadWriteDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/io/files/FileReadWriteDemo.cpp -o IoFileReadWriteDemo && ./IoFileReadWriteDemo
```
