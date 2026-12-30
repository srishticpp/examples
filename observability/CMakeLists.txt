# com::srishticpp::observability -- metrics, tracing, health, and the exporter
# contracts. Everything here is in-process and deterministic: no collector, no
# agent, no network.
#
# Every example lives in its package tree, com/example/observability/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(ObservabilityMetricsDemo com/example/observability/MetricsDemo.cpp)
srishti_example(ObservabilityHealthDemo com/example/observability/HealthDemo.cpp
                                        com/example/observability/DatabaseIndicator.cpp
                                        com/example/observability/PaymentGatewayIndicator.cpp)
