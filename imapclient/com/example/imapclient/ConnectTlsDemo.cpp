// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti IMAP client: connect with implicit TLS and authenticate.
//
// This example shows the two halves of establishing an IMAP session:
//
//   1. Building an immutable, validated client configuration through the
//      public `ImapClient` builder. The builder defaults to implicit TLS
//      on port 993 and refuses to carry credentials over a plaintext
//      transport, so a misconfiguration is caught before any connection is
//      attempted.
//
//   2. Opening the encrypted transport and running the opening dialogue:
//      read the server greeting, ask for CAPABILITY, LOGIN with the
//      configured credentials, and LOGOUT. TLS is established before any
//      credential is sent.
//
// It needs a live IMAP server, configured via the environment (never
// argv), and exits gracefully when SRISHTI_IMAP_DEMO_HOST is unset:
//   export SRISHTI_IMAP_DEMO_HOST=imap.example.com
//   export SRISHTI_IMAP_DEMO_PORT=993          # optional (default 993)
//   export SRISHTI_IMAP_DEMO_USER=user@example.com
//   export SRISHTI_IMAP_DEMO_PASS=secret
#include "com/example/imapclient/DemoConfig.hpp"
#include "com/example/imapclient/ImapExampleSupport.hpp"
#include "com/example/imapclient/TagGenerator.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/mail/imap/ImapClient.hpp"
#include "com/srishticpp/mail/imap/ImapCredentials.hpp"
#include "com/srishticpp/net/Socket.hpp"
#include "com/srishticpp/net/ssl/SSLParameters.hpp"
#include "com/srishticpp/net/ssl/SSLSocket.hpp"
#include "com/srishticpp/net/ssl/SSLSocketFactory.hpp"
#include "com/srishticpp/time/Duration.hpp"

#include "com/srishticpp/lang/InputStreamReader.hpp"
#include "com/srishticpp/lang/OutputStreamWriter.hpp"
using com::srishticpp::net::Socket;
using com::srishticpp::time::Duration;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail::imap;
using namespace com::srishticpp::net::ssl;

namespace com::example::imapclient {

/// Runnable example: connect with implicit TLS and authenticate.
class ConnectTlsDemo {
public:
   static void main(sunused const Array<String>& args) {
      const DemoConfig config = DemoConfig::fromEnvironment();

      if (!config.hasHost()) {
         ImapExampleSupport::printMissingHostHint();
         return;
      }

      // (1) Build the validated, immutable client configuration. The
      // builder enforces the TLS-before-credentials rule at build().
      ImapClient::Builder builder =
         ImapClient::newBuilder()
         .host(config.getHost())
         .port(config.getPort())
         .security(ImapConnectionSecurity::TLS)   // the default, shown explicitly
         .connectTimeout(Duration::ofSeconds(10_sl))
         .readTimeout(Duration::ofSeconds(30_sl));

      if (config.hasPassword()) {
         builder.credentials(ImapCredentials(config.getUser(), config.getPassword()));
      }

      // build() hands back an owning handle: ImapClient is an identity object
      // that owns connections, so it is never copied by value.
      const SafePointer<ImapClient> client = builder.build();

      System::out.println("configured "_s + client->toString());   // no secrets

      // (2) Open the encrypted transport and run the opening dialogue.
      Socket tcp(config.getHost(), config.getPort());
      const SSLSocketFactory factory("TLS"_s, SSLParameters());
      SSLSocket tls = factory.createSocket(tcp, config.getHost());

      SafePointer<InputStream> input = tls.getInputStream();
      InputStreamReader        reader(input);
      OutputStreamWriter       writer(tls.getOutputStream());

      const String greeting = reader.readLine();

      System::out.println("S: "_s +
                          (greeting.isNull() ? "(no greeting)"_s : greeting));

      TagGenerator tags;

      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "CAPABILITY"_s);

      if (config.hasPassword()) {
         // The password is on the wire but redacted in the printed log.
         const String tag = tags.next();

         if (ImapExampleSupport::exchange(reader, writer, tag,
                                          String::format(
                                             "LOGIN {} {}"_s,
                                             ImapExampleSupport::quoted(config.getUser()),
                                             ImapExampleSupport::quoted(config.getPassword())),
                                          "LOGIN <redacted>"_s)) {
            System::out.println("authenticated as "_s + config.getUser());
         }
      } else {
         System::out.println("(set _USER and _PASS to authenticate)"_s);
      }
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "LOGOUT"_s);
      tls.close();
   }
};
} // namespace com::example::imapclient

SRISHTI_MAIN(com::example::imapclient::ConnectTlsDemo)
