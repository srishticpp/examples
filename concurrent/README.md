# concurrent examples

## Module purpose

Threads, executors, futures and synchronization

## Required installation feature

Install the SDK with the `core` feature selected; these examples are then staged under `<version>/examples/concurrent/`.

## Primary namespace

`com::srishticpp::concurrent`

## Start here

[`com/example/concurrent/threads/ThreadDemo.cpp`](com/example/concurrent/threads/ThreadDemo.cpp) — starting threads and sharing state safely.

## Examples by capability

### coordination

Make threads wait for each other: latches, barriers, semaphores, queues.

- [`com/example/concurrent/coordination/CountDownLatchDemo.cpp`](com/example/concurrent/coordination/CountDownLatchDemo.cpp) — waiting for a group of tasks with CountDownLatch.
- [`com/example/concurrent/coordination/CyclicBarrierDemo.cpp`](com/example/concurrent/coordination/CyclicBarrierDemo.cpp) — synchronizing threads in rounds with CyclicBarrier.
- [`com/example/concurrent/coordination/SemaphoreDemo.cpp`](com/example/concurrent/coordination/SemaphoreDemo.cpp) — bounding concurrency with a Semaphore.

### executors

Run work on a pool instead of a thread you manage.

- [`com/example/concurrent/executors/ExecutorDemo.cpp`](com/example/concurrent/executors/ExecutorDemo.cpp) — running tasks on a thread pool.
- [`com/example/concurrent/executors/ForkJoinDemo.cpp`](com/example/concurrent/executors/ForkJoinDemo.cpp) — divide-and-conquer with fork/join.
- [`com/example/concurrent/executors/ScheduledExecutorDemo.cpp`](com/example/concurrent/executors/ScheduledExecutorDemo.cpp) — delayed and periodic tasks with a scheduler.
- [`com/example/concurrent/executors/TaskGraphDemo.cpp`](com/example/concurrent/executors/TaskGraphDemo.cpp) — scheduling dependent work with a task graph.

### futures

Compose asynchronous results.

- [`com/example/concurrent/futures/CompletableFutureDemo.cpp`](com/example/concurrent/futures/CompletableFutureDemo.cpp) — promises with CompletableFuture.
- [`com/example/concurrent/futures/FutureDemo.cpp`](com/example/concurrent/futures/FutureDemo.cpp) — getting a result back from a pooled task.

### locks

Mutual exclusion and condition waiting.

- [`com/example/concurrent/locks/ConditionDemo.cpp`](com/example/concurrent/locks/ConditionDemo.cpp) — waiting and signalling with a Condition.
- [`com/example/concurrent/locks/ReentrantLockDemo.cpp`](com/example/concurrent/locks/ReentrantLockDemo.cpp) — mutual exclusion with ReentrantLock.

### threads

Start a thread and wait for it.

- [`com/example/concurrent/threads/ThreadDemo.cpp`](com/example/concurrent/threads/ThreadDemo.cpp) — starting threads and sharing state safely.

## APIs demonstrated

`Atomic`, `Callable`, `CompletableFuture`, `Condition`, `CountDownLatch`, `CyclicBarrier`, `Executors`, `Future`, `RecursiveTask`, `ReentrantLock`, `RunnableTask`, `ScheduledFuture`, `ScheduledThreadPoolExecutor`, `Semaphore`, `TaskGraphBuilder`, `TaskGraphExecutor`, `TaskGraphResult`, `TaskNode`, `Thread`, `ThreadPoolExecutor`, `TimeUnit`, `Void`

## Dependencies

These examples also use: [`lang`](../lang/), [`time`](../time/), [`util`](../util/).

## Examples that need setup before they run

None — every example here is deterministic and offline.

## Build and run

```sh
cmake -S .. -B ../build
cmake --build ../build --target ConcurrentThreadDemo
../build/concurrent/ConcurrentThreadDemo
```

On a multi-config generator (Visual Studio, Xcode) the binary lands in a per-config directory instead — `../build/concurrent/ConcurrentThreadDemo` becomes `../build/concurrent/Release/ConcurrentThreadDemo` (add `.exe` on Windows), and the build needs `--config Release`.

It is not a single translation unit -- it also needs `com/example/concurrent/threads/Counter.cpp` -- so a standalone compile must name those too:

```sh
srishtic -I. -Icom/example/concurrent/threads com/example/concurrent/threads/ThreadDemo.cpp com/example/concurrent/threads/Counter.cpp -o ConcurrentThreadDemo && ./ConcurrentThreadDemo
```
