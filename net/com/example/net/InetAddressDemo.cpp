// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / net: inspecting an IP address with InetAddress.
//
// InetAddress models a host's IP address and answers classification questions
// (loopback, site-local, multicast, ...). To stay deterministic and offline we
// only ever pass numeric literals, never a hostname that would trigger DNS.
// Java analogy: java.net.InetAddress.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/InetAddress.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;

namespace com::example::net {

/// Runnable example: inspecting an IP address with InetAddress.
class InetAddressDemo {
public:
   static void main(sunused const Array<String>& args) {
      // getByName on a numeric literal parses the address without any DNS lookup.
      const InetAddress loopback = InetAddress::getByName("127.0.0.1"_s);

      System::out.println("host name     = "_s + loopback.getHostName());
      System::out.println("host address  = "_s + loopback.getHostAddress());
      System::out.println("isLoopback    = "_s + loopback.isLoopbackAddress());
      System::out.println("isMulticast   = "_s + loopback.isMulticastAddress());
      System::out.println("isAnyLocal    = "_s + loopback.isAnyLocalAddress());

      // getAddress() returns the raw 4 bytes of the IPv4 address.
      const Array<subyte> raw = loopback.getAddress();
      System::out.print("raw bytes     ="_s);
      for (sint i = 0_si; i < raw.length(); ++i) {
         System::out.print(" "_s + static_cast<sint>(raw[i]));
      }
      System::out.println(""_s);

      // A site-local address is classified differently from a loopback address.
      const InetAddress lan = InetAddress::getByName("192.168.1.10"_s);
      System::out.println("192.168.1.10 isSiteLocal = "_s + lan.isSiteLocalAddress());
   }
};
} // namespace com::example::net

SRISHTI_MAIN(com::example::net::InetAddressDemo)
