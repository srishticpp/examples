// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Send one payload through a loopback-only local SSH forward. The configured
// remote destination should be a TCP echo service.
//
// In addition to the common SSH variables, set:
//   SRISHTI_SSH_DEMO_FORWARD_HOST, SRISHTI_SSH_DEMO_FORWARD_PORT
// Optional: SRISHTI_SSH_DEMO_FORWARD_PAYLOAD.
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/OutputStream.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/StringBuilder.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/net/InetAddress.hpp"
#include "com/srishticpp/net/InetSocketAddress.hpp"
#include "com/srishticpp/net/Socket.hpp"
#include "com/srishticpp/ssh/SshException.hpp"
#include "com/srishticpp/ssh/SshHostKeyPolicy.hpp"
#include "com/srishticpp/ssh/SshSecret.hpp"
#include "com/srishticpp/ssh/client/SshClient.hpp"
#include "com/srishticpp/ssh/client/SshClientBuilder.hpp"
#include "com/srishticpp/ssh/client/SshLocalPortForward.hpp"
#include "com/srishticpp/ssh/client/SshSession.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::net;
using namespace com::srishticpp::ssh;
using namespace com::srishticpp::ssh::client;

namespace com::example::sshclient::tunneling {

/// Runnable example: Send one payload through a loopback-only local SSH forward. The configured.
class SshLocalForwardDemo {
public:
   static void main(sunused const Array<String>& args) {
      const String host        = System::getEnv("SRISHTI_SSH_DEMO_HOST"_s);
      const String user        = System::getEnv("SRISHTI_SSH_DEMO_USER"_s);
      const String password    = System::getEnv("SRISHTI_SSH_DEMO_PASSWORD"_s);
      const String forwardHost =
         System::getEnv("SRISHTI_SSH_DEMO_FORWARD_HOST"_s);
      const String forwardPort =
         System::getEnv("SRISHTI_SSH_DEMO_FORWARD_PORT"_s);

      if (host.isNull() || user.isNull() || password.isNull() ||
          forwardHost.isNull() || forwardPort.isNull()) {
         System::out.println(
            "Set SSH demo HOST/USER/PASSWORD and FORWARD_HOST/FORWARD_PORT."_s);
         return;
      }
      const String portText          = System::getEnv("SRISHTI_SSH_DEMO_PORT"_s);
      const String configuredPayload =
         System::getEnv("SRISHTI_SSH_DEMO_FORWARD_PAYLOAD"_s);
      const String payload = configuredPayload.isNull()
         ? "hello through local forwarding\n"_s : configuredPayload;

      try {
         const SshClient sshClient = SshClient::newBuilder()
                                     .host(host)
                                     .port(portText.isNull()
                                              ? 22_si : Integer::parseInt(portText))
                                     .username(user)
                                     .password(SshSecret::of(password))
                                     .hostKeyPolicy(SshHostKeyPolicy::ACCEPT_NEW)
                                     .build();
         SshSession          session  = sshClient.connect();
         const InetAddress   loopback = InetAddress::getLoopbackAddress();
         SshLocalPortForward forward  = session.forwardLocal(
            InetSocketAddress(loopback, 0_si),
            InetSocketAddress::createUnresolved(
               forwardHost, Integer::parseInt(forwardPort)));
         Socket client(loopback, forward.localAddress().getPort());
         SafePointer<OutputStream> output = client.getOutputStream();
         SafePointer<InputStream>  input  = client.getInputStream();

         output->write(payload.getBytes());
         client.shutdownOutput();
         System::out.println("echo: "_s + readAll(input));
         client.close();
         forward.close();
         session.close();
      } catch (const SshException& failure) {
         System::err.println("SSH failed: "_s + failure.getMessage());
      }
   }

private:
   static String readAll(SafePointer<InputStream> input) {
      StringBuilder text;
      sint          value;

      while ((value = input->read()) >= 0_si) {
         text.append(static_cast<schar>(value));
      }
      return(text.toString());
   }
};
} // namespace com::example::sshclient::tunneling

SRISHTI_MAIN(com::example::sshclient::tunneling::SshLocalForwardDemo)
