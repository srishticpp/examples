// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / net: a UDP datagram round-trip over loopback.
//
// DatagramSocket sends/receives connectionless UDP packets carried in a
// DatagramPacket. Because UDP needs no accept()/connect() handshake, the whole
// send-and-receive-back exchange runs on a single thread: a bound receiver and
// a sender, both on 127.0.0.1. Java analogy: java.net.DatagramSocket /
// java.net.DatagramPacket.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/DatagramPacket.hpp"
#include "com/srishticpp/net/DatagramSocket.hpp"
#include "com/srishticpp/net/InetAddress.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;

namespace com::example::net {

/// Runnable example: a UDP datagram round-trip over loopback.
class DatagramEchoDemo {
public:
   static void main(sunused const Array<String>& args) {
      const InetAddress loopback = InetAddress::getByName("127.0.0.1"_s);

      // Both sockets bind to an ephemeral port on the loopback interface.
      DatagramSocket receiver(0_si, loopback);
      DatagramSocket sender(0_si, loopback);

      receiver.setSoTimeout(2000_si);
      sender.setSoTimeout(2000_si);
      System::out.println("receiver bound on 127.0.0.1:"_s + receiver.getLocalPort());

      // Sender -> receiver: address the packet to the receiver's port.
      const Array<subyte> ping = "ping"_s.getBytes();
      DatagramPacket      outbound(ping, ping.length(), loopback, receiver.getLocalPort());
      sender.send(outbound);

      // Receive into a fresh buffer, then decode the bytes that arrived.
      Array<subyte>  inboundBuffer = Array<subyte>::filled(16_si, subyte());
      DatagramPacket inbound(inboundBuffer, inboundBuffer.length());
      receiver.receive(inbound);
      const String received =
         String(inbound.getData(), inbound.getOffset(), inbound.getLength(), Charset::UTF_8);
      System::out.formatln(
         "receiver got    = {} from {}"_s,
         received, inbound.getAddress().getHostAddress());

      // Reply back to whoever sent the packet.
      receiver.connect(inbound.getAddress(), inbound.getPort());
      const Array<subyte> pong = "pong"_s.getBytes();
      DatagramPacket      reply(pong, pong.length());
      receiver.send(reply);

      Array<subyte>  replyBuffer = Array<subyte>::filled(16_si, subyte());
      DatagramPacket receivedReply(replyBuffer, replyBuffer.length());
      sender.receive(receivedReply);
      System::out.println(
         "sender got back = "_s +
         String(receivedReply.getData(), receivedReply.getOffset(), receivedReply.getLength(),
                Charset::UTF_8));

      sender.close();  // close sender socket explicitly
      receiver.close(); // close receiver socket explicitly
   }
};
} // namespace com::example::net

SRISHTI_MAIN(com::example::net::DatagramEchoDemo)
