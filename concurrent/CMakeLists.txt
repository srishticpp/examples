# com::srishticpp::concurrent -- threads, locks, executors, futures, and the
# coordination primitives used to build concurrent application code.
#
# Every example lives in its package tree, com/example/concurrent/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(ConcurrentThreadDemo com/example/concurrent/threads/ThreadDemo.cpp
                                     com/example/concurrent/threads/Counter.cpp)

srishti_example(ConcurrentReentrantLockDemo com/example/concurrent/locks/ReentrantLockDemo.cpp)
srishti_example(ConcurrentConditionDemo     com/example/concurrent/locks/ConditionDemo.cpp)

srishti_example(ConcurrentExecutorDemo          com/example/concurrent/executors/ExecutorDemo.cpp)
srishti_example(ConcurrentScheduledExecutorDemo com/example/concurrent/executors/ScheduledExecutorDemo.cpp)
srishti_example(ConcurrentForkJoinDemo com/example/concurrent/executors/ForkJoinDemo.cpp
                                       com/example/concurrent/executors/SumTask.cpp)
srishti_example(ConcurrentTaskGraphDemo         com/example/concurrent/executors/TaskGraphDemo.cpp)

srishti_example(ConcurrentFutureDemo            com/example/concurrent/futures/FutureDemo.cpp)
srishti_example(ConcurrentCompletableFutureDemo com/example/concurrent/futures/CompletableFutureDemo.cpp)

srishti_example(ConcurrentCountDownLatchDemo com/example/concurrent/coordination/CountDownLatchDemo.cpp)
srishti_example(ConcurrentCyclicBarrierDemo  com/example/concurrent/coordination/CyclicBarrierDemo.cpp)
srishti_example(ConcurrentSemaphoreDemo      com/example/concurrent/coordination/SemaphoreDemo.cpp)
