# com::srishticpp::http::server -- the embedded HTTP server. Every demo binds an
# ephemeral port and stops, so the group is safe to run offline.
#
# Each demo sits in the package folder its namespace spells,
# com/example/httpserver/<capability>/, with the handler classes it routes to
# beside it as their own .hpp/.cpp; this directory is the include root.
srishti_example(HttpServerHelloDemo
  com/example/httpserver/basic/HelloDemo.cpp
  com/example/httpserver/basic/HelloHandler.cpp)

srishti_example(HttpServerJsonEndpointDemo
  com/example/httpserver/routing/JsonEndpointDemo.cpp
  com/example/httpserver/routing/StatusHandler.cpp)
srishti_example(HttpServerStaticFileDemo
  com/example/httpserver/routing/StaticFileDemo.cpp
  com/example/httpserver/routing/FileHandler.cpp)

srishti_example(HttpServerAccessControlDemo
  com/example/httpserver/security/AccessControlDemo.cpp
  com/example/httpserver/security/AppHandler.cpp)
srishti_example(HttpServerClientAddressDemo
  com/example/httpserver/security/ClientAddressDemo.cpp
  com/example/httpserver/security/WhoAmIHandler.cpp)
srishti_example(HttpServerAbuseProtectionDemo
  com/example/httpserver/security/AbuseProtectionDemo.cpp
  com/example/httpserver/security/HelloHandler.cpp)

srishti_example(HttpServerWebSocketUpgradeDemo
  com/example/httpserver/websocket/WebSocketUpgradeDemo.cpp
  com/example/httpserver/websocket/EchoSocketHandler.cpp)

srishti_example(HttpServerBuilderOptionsDemo
  com/example/httpserver/configuration/BuilderOptionsDemo.cpp
  com/example/httpserver/configuration/HelloHandler.cpp)
srishti_example(HttpServerConfigEndpointDemo
  com/example/httpserver/configuration/ConfigEndpointDemo.cpp
  com/example/httpserver/configuration/AppHandler.cpp)

srishti_example(HttpServerMetricsEndpointDemo
  com/example/httpserver/operations/MetricsEndpointDemo.cpp
  com/example/httpserver/operations/AppHandler.cpp)
srishti_example(HttpServerConcurrencyLimitPatternsDemo
  com/example/httpserver/operations/ConcurrencyLimitPatternsDemo.cpp
  com/example/httpserver/operations/EchoHandler.cpp)

# The worker demos share WorkerProbe (port probing and loopback GETs), PidHandler
# and LogWatch, each its own class in the workers package.
srishti_example(HttpServerWorkersDemo
  com/example/httpserver/workers/WorkersDemo.cpp
  com/example/httpserver/workers/PidHandler.cpp
  com/example/httpserver/workers/CrashHandler.cpp
  com/example/httpserver/workers/WorkerProbe.cpp)
srishti_example(HttpServerWorkersMonitoringDemo
  com/example/httpserver/workers/WorkersMonitoringDemo.cpp
  com/example/httpserver/workers/PidHandler.cpp
  com/example/httpserver/workers/DieHandler.cpp
  com/example/httpserver/workers/LogWatch.cpp
  com/example/httpserver/workers/WorkerProbe.cpp)
srishti_example(HttpServerWorkersRestartBudgetDemo
  com/example/httpserver/workers/WorkersRestartBudgetDemo.cpp
  com/example/httpserver/workers/NeverHandler.cpp
  com/example/httpserver/workers/LogWatch.cpp)
srishti_example(HttpServerWorkersGracefulShutdownDemo
  com/example/httpserver/workers/WorkersGracefulShutdownDemo.cpp
  com/example/httpserver/workers/PidHandler.cpp
  com/example/httpserver/workers/SlowHandler.cpp
  com/example/httpserver/workers/WorkerProbe.cpp)
srishti_example(HttpServerWorkersCommandDemo
  com/example/httpserver/workers/WorkersCommandDemo.cpp
  com/example/httpserver/workers/PidHandler.cpp
  com/example/httpserver/workers/WorkerProbe.cpp)

# These four verify their own server by calling it back with the HTTP CLIENT,
# which is a SEPARATE installable feature -- an SDK can have HTTP Server and
# Examples without it. Probe com/srishticpp/http/client, not .../http: the
# latter is the shared HTTP vocabulary and ships with Core, so it is present
# even when no client is installed.
if(EXISTS "${SRISHTI_INCLUDE_DIR}/com/srishticpp/http/client/HttpClient.hpp")
  srishti_example(HttpServerRouteGroupDemo
    com/example/httpserver/routing/RouteGroupDemo.cpp
    com/example/httpserver/routing/TextHandler.cpp)
  srishti_example(HttpServerCorsFilterDemo
    com/example/httpserver/filters/CorsFilterDemo.cpp
    com/example/httpserver/filters/DataHandler.cpp)
  srishti_example(HttpServerCompressionFilterDemo
    com/example/httpserver/filters/CompressionFilterDemo.cpp
    com/example/httpserver/filters/ReportHandler.cpp)
else()
  message(STATUS
    "Skipping 4 httpserver examples: they call their own server back with "
    "the HTTP Client, which is not installed")
endif()

# Copy-ready real-application starter (config-driven, keeps running). It is a
# self-contained project that can be lifted out on its own: its directory is its
# include root, and every source sits beside its header in the package tree
# minimal-server/com/example/httpserver/minimal/.
srishti_example(srishti-example-httpserver-minimal
  minimal-server/com/example/httpserver/minimal/MinimalServer.cpp
  minimal-server/com/example/httpserver/minimal/DatabaseSetup.cpp
  minimal-server/com/example/httpserver/minimal/ResponseWriter.cpp
  minimal-server/com/example/httpserver/minimal/bean/UserBean.cpp
  minimal-server/com/example/httpserver/minimal/controller/UserController.cpp
  minimal-server/com/example/httpserver/minimal/entity/UserEntity.cpp
  minimal-server/com/example/httpserver/minimal/handler/EchoHandler.cpp
  minimal-server/com/example/httpserver/minimal/handler/ErrorHandler.cpp
  minimal-server/com/example/httpserver/minimal/handler/HelloHandler.cpp
  minimal-server/com/example/httpserver/minimal/handler/HomeHandler.cpp
  minimal-server/com/example/httpserver/minimal/repository/UserRepository.cpp
  minimal-server/com/example/httpserver/minimal/request/UserRequest.cpp
  minimal-server/com/example/httpserver/minimal/response/ErrorResponse.cpp
  minimal-server/com/example/httpserver/minimal/response/MessageResponse.cpp
  minimal-server/com/example/httpserver/minimal/response/UserResponse.cpp
  minimal-server/com/example/httpserver/minimal/response/UsersResponse.cpp
  minimal-server/com/example/httpserver/minimal/service/UserService.cpp
  # The reflection registrations, one per reflected class; srishti_reflection()
  # below makes each SR_CLASS register when the program loads.
  minimal-server/com/example/httpserver/minimal/bean/UserBean.reflect.cpp
  minimal-server/com/example/httpserver/minimal/controller/UserController.reflect.cpp
  minimal-server/com/example/httpserver/minimal/entity/UserEntity.reflect.cpp
  minimal-server/com/example/httpserver/minimal/repository/UserRepository.reflect.cpp
  minimal-server/com/example/httpserver/minimal/request/UserRequest.reflect.cpp
  minimal-server/com/example/httpserver/minimal/response/ErrorResponse.reflect.cpp
  minimal-server/com/example/httpserver/minimal/response/MessageResponse.reflect.cpp
  minimal-server/com/example/httpserver/minimal/response/UserResponse.reflect.cpp
  minimal-server/com/example/httpserver/minimal/response/UsersResponse.reflect.cpp
  minimal-server/com/example/httpserver/minimal/service/UserService.reflect.cpp)
srishti_reflection(srishti-example-httpserver-minimal)
target_include_directories(srishti-example-httpserver-minimal PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/minimal-server)
