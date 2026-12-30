# bluetooth examples

## Module purpose

Bluetooth Low Energy scanning, connections and GATT

## Required installation feature

Install the SDK with the `bluetooth` feature selected; these examples are then staged under `<version>/examples/bluetooth/`.

## Primary namespace

`com::srishticpp::bluetooth`

## Start here

[`com/example/bluetooth/BluetoothDemo.cpp`](com/example/bluetooth/BluetoothDemo.cpp) — list the paired devices, scan for nearby devices, then connect to one you name and list its services and characteristics, reading what can be read.

## Examples by capability

### bluetooth

Everything this module does; it is small enough to keep flat.

- [`com/example/bluetooth/BluetoothDemo.cpp`](com/example/bluetooth/BluetoothDemo.cpp) — list the paired devices, scan for nearby devices, then connect to one you name and list its services and characteristics, reading what can be read.

## APIs demonstrated

`BluetoothAdapter`, `BluetoothDevice`, `BluetoothDeviceType`, `BluetoothPairedDevice`, `BluetoothScanResult`, `BluetoothScanner`, `GattCharacteristic`, `GattClient`, `GattProperty`, `GattService`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target BluetoothDemo
../build/bluetooth/BluetoothDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/bluetooth/BluetoothDemo` becomes `../build/bluetooth/Release/BluetoothDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/bluetooth/BluetoothDemo.cpp -o BluetoothDemo && ./BluetoothDemo
```
