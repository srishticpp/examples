# Every example of this module lives in its package tree, com/example/web/...;
# paths here are relative to this directory, which srishti_example makes the
# include root.
srishti_example(WebHelloDemo
                com/example/web/HelloWebDemo.cpp
                com/example/web/HelloController.cpp)
srishti_example(WebApplicationFeaturesDemo
                com/example/web/WebApplicationFeaturesDemo.cpp
                com/example/web/CreateUserRequest.cpp
                com/example/web/CreateUserJsonAdapter.cpp
                com/example/web/CreateUserJsonWriter.cpp
                com/example/web/CreateUserValidator.cpp
                com/example/web/UserController.cpp
                com/example/web/DemoFailure.cpp
                com/example/web/FailureHandler.cpp
                com/example/web/DemoFailureMapper.cpp
                com/example/web/MethodAuditFilter.cpp
                com/example/web/CompletionAuditInterceptor.cpp
                com/example/web/AnonymousResolver.cpp
                com/example/web/AdminHandler.cpp)
srishti_example(WebAsyncStreamingDemo
                com/example/web/WebAsyncStreamingDemo.cpp
                com/example/web/CompletedAsyncHandler.cpp
                com/example/web/FileStreamingBody.cpp
                com/example/web/FileDownloadHandler.cpp)
