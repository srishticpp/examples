# com::srishticpp::resilience -- explicit, composable fault-tolerance policies:
# retry, circuit breaker, rate limit, bulkhead, timeout, and fallback. Each is
# declared once and then wraps any callable.
#
# Every example lives in its package tree, com/example/resilience/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(ResilienceRetryDemo          com/example/resilience/RetryDemo.cpp)
srishti_example(ResilienceCircuitBreakerDemo com/example/resilience/CircuitBreakerDemo.cpp)
srishti_example(ResilienceRateLimiterDemo    com/example/resilience/RateLimiterDemo.cpp)
