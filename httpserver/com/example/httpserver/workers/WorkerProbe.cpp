// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Loopback probes the worker demos use to find a port and call their own fleet.
#include "com/example/httpserver/workers/WorkerProbe.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Reader.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/Writer.hpp"
#include "com/srishticpp/net/InetAddress.hpp"
#include "com/srishticpp/net/InetSocketAddress.hpp"
#include "com/srishticpp/net/ServerSocket.hpp"
#include "com/srishticpp/net/Socket.hpp"

#include "com/srishticpp/lang/InputStreamReader.hpp"
#include "com/srishticpp/lang/OutputStreamWriter.hpp"
using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;

namespace com::example::httpserver::workers {
sint WorkerProbe::probeFreePort() {
   ServerSocket probe;

   probe.bind(InetSocketAddress(InetAddress::getByName("127.0.0.1"_s), 0_si));
   const sint port = probe.getLocalPort();
   probe.close();
   return(port);
}

String WorkerProbe::httpGet(sint port, const String& path) {
   return(httpGet(port, path, 2000_si));
}

String WorkerProbe::httpGet(sint port, const String& path, sint timeoutMillis) {
   try {
      Socket socket;
      socket.setSoTimeout(timeoutMillis);
      socket.connect(
         InetSocketAddress(InetAddress::getByName("127.0.0.1"_s), port),
         timeoutMillis);

      OutputStreamWriter writer(socket.getOutputStream());
      writer.write(String::format("GET {} HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n"_s, path));
      writer.flush();

      InputStreamReader reader(socket.getInputStream());
      StringBuilder     response;
      for (String line = reader.readLine(); !line.isNull();
           line = reader.readLine()) {
         response.append(line).append("\n"_s);
      }
      socket.close();

      const String text = response.toString();
      if (!text.contains("HTTP/1.1 200"_s)) {
         return(String::SNULL);
      }
      // Headers and body are newline-separated lines; the body is the last.
      const Array<String> lines = text.trim().split('\n');
      return(lines[lines.length() - 1_si]);
   } catch (const Throwable&) {
      return(String::SNULL);
   }
}

String WorkerProbe::awaitHttpGet(sint port, const String& path) {
   const slong deadline = System::currentTimeMillis() + 15000_sl;

   while (System::currentTimeMillis() < deadline) {
      const String body = httpGet(port, path);
      if (!body.isNull()) {
         return(body);
      }
      Thread::sleep(50_sl);
   }
   return(String::SNULL);
}
} // namespace com::example::httpserver::workers
