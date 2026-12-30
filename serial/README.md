# serial examples

## Module purpose

Serial ports read and written through streams

## Required installation feature

Install the SDK with the `serial` feature selected; these examples are then staged under `<version>/examples/serial/`.

## Primary namespace

`com::srishticpp::serial`

## Start here

[`com/example/serial/SerialDemo.cpp`](com/example/serial/SerialDemo.cpp) — list the serial ports, then open one, send a line and print what comes back, telling a timeout from an unplugged device.

## Examples by capability

### serial

Everything this module does; it is small enough to keep flat.

- [`com/example/serial/SerialDemo.cpp`](com/example/serial/SerialDemo.cpp) — list the serial ports, then open one, send a line and print what comes back, telling a timeout from an unplugged device.

## APIs demonstrated

`SerialException`, `SerialPort`, `SerialPortConfig`, `SerialPortInfo`, `SerialReadStatus`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SerialDemo
../build/serial/SerialDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/serial/SerialDemo` becomes `../build/serial/Release/SerialDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/serial/SerialDemo.cpp -o SerialDemo && ./SerialDemo
```
