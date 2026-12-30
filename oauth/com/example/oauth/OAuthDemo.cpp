// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti oauth: sign in to an OpenID Connect provider you name and show who signed in. With an issuer and a client
// identifier registered with it, the program discovers the provider's endpoints and signs you in through your
// browser, coming back to a loopback address it listens on (register http://127.0.0.1/callback as the redirect);
// add --device to sign in with a code on another device instead:
//    OAuthDemo https://accounts.example.com my-client-id
//    OAuthDemo https://accounts.example.com my-client-id --device
#include "com/srishticpp/concurrent/ExecutionException.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/oauth/OAuthClient.hpp"
#include "com/srishticpp/oauth/OAuthException.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::oauth;
using com::srishticpp::concurrent::ExecutionException;
using com::srishticpp::net::URI;

namespace com::example::oauth {

class OAuthDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::out.println("usage: OAuthDemo <issuer> <client-id> [--device]"_s);
         return;
      }
      try {
         const OAuthProvider provider = OAuthDiscovery::discover(URI(args[0_si])).get();
         const OAuthClient   client(provider, args[1_si]);
         const sbool         device = args.length() > 2_si && args[2_si].equals("--device"_s);
         const TokenResponse tokens = device ? signInWithCode(client) : signInWithBrowser(client);

         System::out.println(String::format("signed in: {}"_s, tokens));
         if (!tokens.idToken().isEmpty()) {
            const IdToken person = client.validateIdToken(tokens).get();

            System::out.println(String::format("subject {} ({})"_s, person.subject(),
                                               person.email().isEmpty() ? "no email shared"_s : person.email()));
         }
      } catch (const ExecutionException& failure) {
         // The cause is the OAuthException the flow failed with.
         System::out.println(String::format("sign-in failed: {}"_s, failure.getCause().getMessage()));
      }
   }

private:
   static TokenResponse signInWithBrowser(const OAuthClient& client) {
      System::out.println("Opening your browser to sign in..."_s);
      return(client.authorize(AuthorizationRequest(Array<String>::of("openid"_s, "email"_s))).get());
   }

   static TokenResponse signInWithCode(const OAuthClient& client) {
      const DeviceAuthorization code = client.startDeviceAuthorization(Array<String>::of("openid"_s)).get();

      System::out.println(String::format("On another device, open {} and enter {}"_s, code.verificationUri(),
                                         code.userCode()));
      return(client.pollDeviceAuthorization(code).get());
   }
};
} // namespace com::example::oauth

SRISHTI_MAIN(com::example::oauth::OAuthDemo)
