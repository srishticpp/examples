# workflow examples

## Module purpose

Workflow steps, context, retries and compensation

## Required installation feature

Install the SDK with the `workflow` feature selected; these examples are then staged under `<version>/examples/workflow/`.

## Primary namespace

`com::srishticpp::workflow`

## Start here

[`com/example/workflow/WorkflowCheckoutDemo.cpp`](com/example/workflow/WorkflowCheckoutDemo.cpp) — compose steps, retry a flaky one, fan out in parallel,.

## Examples by capability

### workflow

Everything this module does; it is small enough to keep flat.

- [`com/example/workflow/WorkflowCheckoutDemo.cpp`](com/example/workflow/WorkflowCheckoutDemo.cpp) — compose steps, retry a flaky one, fan out in parallel,.

## APIs demonstrated

`ActivityStep`, `Executors`, `Future`, `RetryPolicy`, `Workflow`, `WorkflowBuilder`, `WorkflowExecution`

## Dependencies

These examples also use: [`collection`](../collection/), [`concurrent`](../concurrent/), [`context`](../context/), [`io`](../io/), [`json`](../json/), [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target WorkflowCheckoutDemo
../build/workflow/WorkflowCheckoutDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/workflow/WorkflowCheckoutDemo` becomes `../build/workflow/Release/WorkflowCheckoutDemo` (add `.exe` on Windows), and the build needs `--config Release`.

This one is a single file, so the bundled driver can also compile it on its own:

```sh
srishtic -I. com/example/workflow/WorkflowCheckoutDemo.cpp -o WorkflowCheckoutDemo && ./WorkflowCheckoutDemo
```
