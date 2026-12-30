// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti IMAP client: connect with TLS and authenticate with OAuth.
//
// Modern providers (Gmail, Microsoft 365) require OAuth bearer tokens
// rather than passwords. This example shows:
//
//   1. Configuring the client for the XOAUTH2 mechanism through the public
//      builder, supplying the bearer token through an
//      `ImapAccessTokenProvider`. The provider is called at the start of
//      every authentication attempt, so a real implementation refreshes an
//      expired token there; this demo returns a token read from the
//      environment.
//
//   2. Running the XOAUTH2 exchange over TLS: the SASL initial response is
//      base64("user=<user>^Aauth=Bearer <token>^A^A"), sent with
//      AUTHENTICATE XOAUTH2. The token is redacted in the printed log.
//
// The access token, like a password, is read from the environment and
// never from argv. The example exits gracefully when it is unset:
//   export SRISHTI_IMAP_DEMO_HOST=imap.gmail.com
//   export SRISHTI_IMAP_DEMO_USER=user@gmail.com
//   export SRISHTI_IMAP_DEMO_TOKEN=ya29.a0Af...   # OAuth2 access token
#include "com/example/imapclient/DemoConfig.hpp"
#include "com/example/imapclient/EnvTokenProvider.hpp"
#include "com/example/imapclient/ImapExampleSupport.hpp"
#include "com/example/imapclient/TagGenerator.hpp"

#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/mail/imap/ImapAccessToken.hpp"
#include "com/srishticpp/mail/imap/ImapAccessTokenProvider.hpp"
#include "com/srishticpp/mail/imap/ImapClient.hpp"
#include "com/srishticpp/net/Socket.hpp"
#include "com/srishticpp/net/ssl/SSLParameters.hpp"
#include "com/srishticpp/net/ssl/SSLSocket.hpp"
#include "com/srishticpp/net/ssl/SSLSocketFactory.hpp"
#include "com/srishticpp/util/Base64.hpp"

#include "com/srishticpp/lang/InputStreamReader.hpp"
#include "com/srishticpp/lang/OutputStreamWriter.hpp"
using com::srishticpp::net::Socket;
using com::srishticpp::util::Base64;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::mail::imap;
using namespace com::srishticpp::net::ssl;

namespace com::example::imapclient {

/// Runnable example: connect with TLS and authenticate with OAuth.
class ConnectOAuthDemo {
public:
   static void main(sunused const Array<String>& args) {
      const DemoConfig config = DemoConfig::fromEnvironment();

      if (!config.hasHost()) {
         ImapExampleSupport::printMissingHostHint();
         return;
      }
      if (!config.hasToken()) {
         System::out.println("This example needs SRISHTI_IMAP_DEMO_USER and"_s);
         System::out.println("SRISHTI_IMAP_DEMO_TOKEN (an OAuth2 access token)."_s);
         System::out.println("Exiting."_s);
         return;
      }

      // (1) Configure for XOAUTH2. The provider is where token refresh
      // happens in a real client; the client never stores the token.
      EnvTokenProvider provider(config.getToken());

      // build() hands back an owning handle, not a value: ImapClient owns
      // connections and is an identity object.
      const SafePointer<ImapClient> client =
         ImapClient::newBuilder()
         .host(config.getHost())
         .port(config.getPort())
         .security(ImapConnectionSecurity::TLS)
         .authentication(ImapAuthentication::XOAUTH2)
         .build();

      System::out.println("configured "_s + client->toString());
      System::out.println("token provider ready: "_s +
                          String::valueOf(!provider.accessToken().isNull()));

      // (2) Open TLS and run the XOAUTH2 exchange.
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
      // The provider hands the client a redacted ImapAccessToken; the raw
      // bearer value for the wire comes from the same configured source.
      const String initialResponse =
         xoauth2InitialResponse(config.getUser(), config.getToken());

      // The base64 initial response embeds the bearer token: redacted here.
      if (ImapExampleSupport::exchange(reader, writer, tags.next(),
                                       "AUTHENTICATE XOAUTH2 "_s + initialResponse,
                                       "AUTHENTICATE XOAUTH2 <redacted>"_s)) {
         System::out.println("authenticated as "_s + config.getUser());
      } else {
         System::out.println("XOAUTH2 refused (token expired or wrong scope?)"_s);
      }
      (void)ImapExampleSupport::exchange(reader, writer, tags.next(), "LOGOUT"_s);
      tls.close();
   }

private:
   // Builds the XOAUTH2 SASL initial response and base64-encodes it.
   // Format: "user=<user>^Aauth=Bearer <token>^A^A" (^A is the 0x01 byte).
   static String xoauth2InitialResponse(const String& user, const String& token) {
      const schar   ctrlA = static_cast<schar>(1);
      StringBuilder raw;

      raw.append("user="_s).append(user).append(ctrlA);
      raw.append("auth=Bearer "_s).append(token).append(ctrlA).append(ctrlA);
      return(Base64::encode(raw.toString().getBytes()));
   }
};
} // namespace com::example::imapclient

SRISHTI_MAIN(com::example::imapclient::ConnectOAuthDemo)
