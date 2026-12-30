# biometric examples

## Module purpose

Fingerprint, face and device PIN verification

## Required installation feature

Install the SDK with the `biometric` feature selected; these examples are then staged under `<version>/examples/biometric/`.

## Primary namespace

`com::srishticpp::biometric`

## Start here

[`com/example/biometric/BiometricDemo.cpp`](com/example/biometric/BiometricDemo.cpp) — ask whether the device can verify its owner, then show the system's prompt and report how it ended, from a console program.

## Examples by capability

### biometric

Everything this module does; it is small enough to keep flat.

- [`com/example/biometric/BiometricDemo.cpp`](com/example/biometric/BiometricDemo.cpp) — ask whether the device can verify its owner, then show the system's prompt and report how it ended, from a console program. _(needs a person at the machine)_

## APIs demonstrated

`BiometricAuthenticator`, `BiometricAvailability`, `BiometricOutcome`, `BiometricPolicy`, `BiometricRequest`, `BiometricResult`

## Dependencies

These examples also use: [`concurrent`](../concurrent/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

These are left out of an offline smoke run; the rest are deterministic and self-contained.

- `com/example/biometric/BiometricDemo.cpp` — waits for a person at the machine.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target BiometricDemo
../build/biometric/BiometricDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/biometric/BiometricDemo` becomes `../build/biometric/Release/BiometricDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/biometric/BiometricDemo.cpp -o BiometricDemo && ./BiometricDemo
```
