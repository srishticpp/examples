// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / net: a minimal TCP echo over loopback.
//
// ServerSocket accepts inbound TCP connections; Socket is the client end. Here
// a worker Thread binds a ServerSocket to an ephemeral port (port 0 -> the OS
// picks a free one), accepts ONE connection and echoes back every byte it reads
// until the client signals end-of-stream. The main thread connects to
// 127.0.0.1, sends a message, half-closes its output so the server sees EOF,
// then reads the echo back. Java analogy: java.net.ServerSocket /
// java.net.Socket.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/OutputStream.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/net/InetAddress.hpp"
#include "com/srishticpp/net/InetSocketAddress.hpp"
#include "com/srishticpp/net/ServerSocket.hpp"
#include "com/srishticpp/net/Socket.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;

namespace com::example::net {

/// Runnable example: a minimal TCP echo over loopback.
class TcpEchoDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Bind the server to 127.0.0.1 on an OS-chosen free port before starting the
      // worker, so the main thread already knows the port to connect to.
      ServerSocket server;

      server.setReuseAddress(true);
      server.bind(InetSocketAddress(InetAddress::getByName("127.0.0.1"_s), 0_si));
      const sint port = server.getLocalPort();
      System::out.println("server listening on 127.0.0.1:"_s + port);

      // Worker: accept exactly one client, echo every byte until EOF, then close.
      SafePointer<Thread> worker = Thread::of([&] {
            Socket accepted = server.accept();
            accepted.setSoTimeout(2000_si);

            SafePointer<InputStream> serverInput   = accepted.getInputStream();
            SafePointer<OutputStream> serverOutput = accepted.getOutputStream();
            sint b;
            // read() returns -1 once the client half-closes its output stream.
            while ((b = serverInput->read()) != -1_si) {
               serverOutput->write(b);
            }
            serverOutput->flush();

            accepted.close(); // close the accepted socket explicitly
         });
      worker->start();

      // Client side on the main thread.
      Socket client;
      client.setSoTimeout(2000_si);
      client.connect(InetSocketAddress(InetAddress::getByName("127.0.0.1"_s), port), 2000_si);

      const String message = "hello echo"_s;
      SafePointer<OutputStream> clientOutput = client.getOutputStream();
      clientOutput->write(message.getBytes());
      clientOutput->flush();
      // Half-close the output so the server's read loop sees end-of-stream and
      // starts echoing. The input half stays open to receive the echo.
      client.shutdownOutput();

      SafePointer<InputStream> clientInput = client.getInputStream();
      StringBuilder            echoed(message.length());
      sint next;
      // read() returns -1 at end-of-stream and when the timeout passes, so check
      // it before using it as a character.
      while ((next = clientInput->read()) != -1_si) {
         echoed.append(static_cast<schar>(next));
      }
      const String reply = echoed.toString();
      System::out.println("client sent     = "_s + message);
      System::out.println("client received = "_s + reply);

      client.close(); // close client socket explicitly

      worker->join(); // join the worker so the program terminates cleanly
      server.close(); // close the listening socket explicitly

      // A connection cut short or timed out ends the loop above early.
      if (!reply.equals(message)) {
         System::err.println("the echo is incomplete"_s);
         System::exit(1_si);
      }
   }
};
} // namespace com::example::net

SRISHTI_MAIN(com::example::net::TcpEchoDemo)
