# Sources sit in their package tree, com/example/mcpclient/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(McpClientLoopDemo
                com/example/mcpclient/ClientLoopDemo.cpp
                com/example/mcpclient/ScriptedServerTransport.cpp)
srishti_example(McpClientHandlersDemo
                com/example/mcpclient/ClientHandlersDemo.cpp
                com/example/mcpclient/AskingServerTransport.cpp
                com/example/mcpclient/DemoElicitationHandler.cpp
                com/example/mcpclient/DemoSamplingHandler.cpp)
srishti_example(McpClientProcessStdioDemo com/example/mcpclient/ProcessStdioClientDemo.cpp)
srishti_example(McpClientHttpDemo com/example/mcpclient/HttpClientDemo.cpp)
