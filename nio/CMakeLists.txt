# com::srishticpp::nio -- the channel classes: two-way cursors over files and
# sockets. ByteBuffer lives in the nio namespace but is owned by the io
# module, so its example is under examples/io/com/example/io/buffers/.
#
# Every example lives in its package tree, com/example/nio/..., as a Java
# class lives in its package; source paths are relative to this directory,
# which srishti_example makes the include root.
srishti_example(NioFileChannelDemo com/example/nio/FileChannelDemo.cpp)
