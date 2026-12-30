# com::srishticpp::httpgateway -- the layer-7 gateway. These demos bind a real
# port and park in shutdown() until signalled, so they are illustrative and are
# compiled but not executed by run-smoke.sh.
# Sources sit in their package tree, com/example/httpgateway/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(HttpGatewayHelloDemo         com/example/httpgateway/basic/HelloDemo.cpp)
srishti_example(HttpGatewayVirtualHostsDemo  com/example/httpgateway/virtualhosts/VirtualHostsDemo.cpp)
srishti_example(HttpGatewayReverseProxyDemo  com/example/httpgateway/proxy/ReverseProxyDemo.cpp)
srishti_example(HttpGatewayStaticSiteDemo    com/example/httpgateway/staticsite/StaticSiteDemo.cpp)
srishti_example(HttpGatewayConfigFileDemo    com/example/httpgateway/configuration/ConfigFileDemo.cpp)
srishti_example(HttpGatewayHealthAndDrainDemo com/example/httpgateway/operations/HealthAndDrainDemo.cpp)
srishti_example(HttpGatewayObservabilityDemo  com/example/httpgateway/operations/ObservabilityDemo.cpp)
