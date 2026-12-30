# Sources sit in their package tree, com/example/wsclient/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(WebSocketClientConnectDemo
                com/example/wsclient/ConnectDemo.cpp
                com/example/wsclient/EchoListener.cpp)
srishti_example(WebSocketClientTextStreamingDemo
                com/example/wsclient/TextStreamingDemo.cpp
                com/example/wsclient/StreamingListener.cpp)
srishti_example(WebSocketClientReconnectDemo
                com/example/wsclient/ReconnectDemo.cpp
                com/example/wsclient/ManagedListener.cpp)
srishti_example(WebSocketClientBackpressureDemo
                com/example/wsclient/BackpressureDemo.cpp
                com/example/wsclient/QuietListener.cpp)
srishti_example(WebSocketClientCompressionDemo
                com/example/wsclient/CompressionDemo.cpp
                com/example/wsclient/CompressListener.cpp)
