# sensors examples

## Module purpose

Motion, light and location sensors

## Required installation feature

Install the SDK with the `sensors` feature selected; these examples are then staged under `<version>/examples/sensors/`.

## Primary namespace

`com::srishticpp::sensors`

## Start here

[`com/example/sensors/SensorsDemo.cpp`](com/example/sensors/SensorsDemo.cpp) — list the device's sensors, read each one present for a second, and ask where the device is, from a console program.

## Examples by capability

### sensors

Everything this module does; it is small enough to keep flat.

- [`com/example/sensors/SensorsDemo.cpp`](com/example/sensors/SensorsDemo.cpp) — list the device's sensors, read each one present for a second, and ask where the device is, from a console program.

## APIs demonstrated

`Geolocator`, `Location`, `LocationError`, `Sensor`, `SensorReading`, `SensorType`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target SensorsDemo
../build/sensors/SensorsDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/sensors/SensorsDemo` becomes `../build/sensors/Release/SensorsDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/sensors/SensorsDemo.cpp -o SensorsDemo && ./SensorsDemo
```
