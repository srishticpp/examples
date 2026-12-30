# testingui examples

## Module purpose

Headless UI tests that drive real controls

## Required installation feature

Install the SDK with the `ui` feature selected; these examples are then staged under `<version>/examples/testingui/`.

## Primary namespace

`com::srishticpp::testing::ui`

## Start here

[`com/example/testingui/robot/UiRobotDemo.cpp`](com/example/testingui/robot/UiRobotDemo.cpp) — fill in a form with a robot and read what each gesture did.

## Examples by capability

### robot

Run a component tree headlessly and act on it the way a person would.

- [`com/example/testingui/robot/UiRobotDemo.cpp`](com/example/testingui/robot/UiRobotDemo.cpp) — fill in a form with a robot and read what each gesture did.

## APIs demonstrated

`EventRecorder`, `UiRobot`, `UiTest`

## Dependencies

These examples also use: [`testing`](../testing/), [`ui`](../ui/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target TestingUiRobotDemo
../build/testingui/TestingUiRobotDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/testingui/TestingUiRobotDemo` becomes `../build/testingui/Release/TestingUiRobotDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/testingui/robot/UiRobotDemo.cpp -o TestingUiRobotDemo && ./TestingUiRobotDemo
```
