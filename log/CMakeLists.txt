# com::srishticpp::log -- the logging framework: loggers, handlers, formatters.
# Every example lives in its package tree, com/example/log/...; paths here are
# relative to this directory, which srishti_example makes the include root.
srishti_example(LogConsoleDemo       com/example/log/ConsoleDemo.cpp)
srishti_example(LogFileHandlerDemo   com/example/log/FileHandlerDemo.cpp)
srishti_example(LogJsonFormatterDemo com/example/log/JsonFormatterDemo.cpp)
srishti_example(LogCustomHandlerDemo
                com/example/log/CustomHandlerDemo.cpp
                com/example/log/CapturingHandler.cpp)
