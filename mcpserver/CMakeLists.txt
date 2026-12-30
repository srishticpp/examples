# com::srishticpp::mcp::server -- exposing application capability over the Model
# Context Protocol.
# Sources sit in their package tree, com/example/mcpserver/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(McpServerToolDemo
                com/example/mcpserver/tools/ToolServerDemo.cpp
                com/example/mcpserver/tools/GreetTool.cpp
                com/example/mcpserver/tools/GreetingService.cpp)
srishti_example(McpServerStdioDemo
                com/example/mcpserver/transports/StdioServerDemo.cpp
                com/example/mcpserver/transports/TextLengthTool.cpp)
srishti_example(McpServerHttpHandlerDemo
                com/example/mcpserver/transports/HttpHandlerDemo.cpp
                com/example/mcpserver/transports/PingTool.cpp)
srishti_example(McpServerHttpSecurityDemo com/example/mcpserver/security/HttpSecurityDemo.cpp)
srishti_example(McpServerResourcesAndPromptsDemo
                com/example/mcpserver/resources/ResourcesAndPromptsDemo.cpp
                com/example/mcpserver/resources/ReleaseNotesProvider.cpp
                com/example/mcpserver/resources/ReviewPrompt.cpp)
srishti_example(McpServerProgressAndCancellationDemo
                com/example/mcpserver/lifecycle/ProgressAndCancellationDemo.cpp
                com/example/mcpserver/lifecycle/CountdownTool.cpp
                com/example/mcpserver/lifecycle/PrintingReporter.cpp)
srishti_example(McpServerPaginationDemo
                com/example/mcpserver/discovery/PaginationDemo.cpp
                com/example/mcpserver/discovery/NamedTool.cpp)
srishti_example(McpServerCompletionDemo
                com/example/mcpserver/discovery/CompletionDemo.cpp
                com/example/mcpserver/discovery/LanguageCompletionProvider.cpp
                com/example/mcpserver/discovery/ReviewPrompt.cpp)
srishti_example(McpServerLoggingLevelDemo com/example/mcpserver/logging/LoggingLevelDemo.cpp)
