# com::srishticpp::net -- URI/URL parsing, host addressing, and the TCP and UDP
# socket APIs. Small module: its examples sit in com/example/net/.
# Sources sit in their package tree, com/example/net/..., as a Java class sits in
# its package; paths are relative to this directory, the include root.
srishti_example(NetUriUrlDemo       com/example/net/UriUrlDemo.cpp)
srishti_example(NetInetAddressDemo  com/example/net/InetAddressDemo.cpp)
srishti_example(NetTcpEchoDemo      com/example/net/TcpEchoDemo.cpp)
srishti_example(NetDatagramEchoDemo com/example/net/DatagramEchoDemo.cpp)
