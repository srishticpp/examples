// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: storing certificates in a KeyStore.
//
// KeyStore mirrors java.security.KeyStore: a keyed database of certificates and
// private keys, addressed by string aliases. Here we create an in-memory PKCS12
// store, add a parsed certificate under an alias, then query it back -- the same
// container a TLS server loads its identity from, or a client loads its trusted
// roots from. Java analogy: KeyStore.getInstance("PKCS12").
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/security/Certificate.hpp"
#include "com/srishticpp/security/CertificateFactory.hpp"
#include "com/srishticpp/security/KeyStore.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::security;

namespace com::example::crypto::keys {

/// Stores a certificate in an in-memory PKCS12 KeyStore and reads it back.
class KeyStoreDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Array<subyte> pem  = demoCertificatePem().getBytes(Charset::UTF_8);
      Certificate         cert =
         CertificateFactory::getInstance("X.509"_s).generateCertificate(pem);

      KeyStore store = KeyStore::getInstance("PKCS12"_s);

      System::out.println("type           = "_s + store.getType());
      System::out.println("initial size   = "_s + store.size());

      // Store the certificate under an alias, then look it up.
      store.setCertificateEntry("localhost"_s, cert);
      System::out.println("size after add = "_s + store.size());
      System::out.println("contains alias = "_s + store.containsAlias("localhost"_s));
      System::out.println("is cert entry  = "_s + store.isCertificateEntry("localhost"_s));

      const Array<String> aliases = store.aliases();
      System::out.println("aliases:"_s);
      for (sint i = 0_si; i < aliases.length(); ++i) {
         System::out.println("  - "_s + aliases[i]);
      }

      Certificate fetched = store.getCertificate("localhost"_s);
      System::out.println("fetched type   = "_s + fetched.getType());
   }

private:
   /// A bundled self-signed certificate for CN=localhost. DEMO ONLY.
   static String demoCertificatePem() {
      return
         ("-----BEGIN CERTIFICATE-----\n"
          "MIIC8zCCAdugAwIBAgIUFX3/ENPRjJNmMCqilul7uWSRBJQwDQYJKoZIhvcNAQEL\n"
          "BQAwFDESMBAGA1UEAwwJbG9jYWxob3N0MB4XDTI2MDYxMDA0MjcwMVoXDTM2MDYw\n"
          "NzA0MjcwMVowFDESMBAGA1UEAwwJbG9jYWxob3N0MIIBIjANBgkqhkiG9w0BAQEF\n"
          "AAOCAQ8AMIIBCgKCAQEAjGdzG9UAlYCzU5EmJYdtH4XLBiMIdwqkP31z/27mexG9\n"
          "Y0nuR7c8c4z5jNaTE4p50NUp8qbFp8TmAYHMvpbhA4kw4D0pSTwXPl0jieT87f7V\n"
          "AvVRLQJgyEJqXElmVW+feUUifgwsMpvOVawy6FPKUF8WmygPxGDczdeWJSMzF4KB\n"
          "gyciLUPrgOC4IvEFs5nbYlFtny++KyWmo7AOuLRF8c064nUdYikdSnvJS5pzVfmk\n"
          "i2ttBxxbo1eftTRpmR22AiRheeUAbPBGGAzCYKAi6G8rrQzzPI7R1Mh83OWvH6+3\n"
          "uuR/mJ/WRGbUL70RFRySDghCGFvOSZ0YFP+oEZw+8QIDAQABoz0wOzAaBgNVHREE\n"
          "EzARgglsb2NhbGhvc3SHBH8AAAEwHQYDVR0OBBYEFCg4gzIRpBPJj4z36rnrMPXW\n"
          "0dXSMA0GCSqGSIb3DQEBCwUAA4IBAQBgW37785aYBympxAyvND1g2TW7FoDXGKvu\n"
          "O7OoCJvCiYbB3nNwLB2PGJApqAroYTsM953hVZPA7U3mwiiQcQeq5qNmoTwUFgD0\n"
          "CNNuOwSxRDLPTWJSQmGn3FI8S3GljRYbzjIJTeAN75mpJBAG3YhoyBOzaKWy0MDD\n"
          "SEsWnw1t3XFJAUBCZ7vgXbH9ZK7YEFJutGliQgy462VVcfvQQJZrz5oTROREyGOa\n"
          "2dxmzfgqQRH3At0MfGAEFR2dQyGZ0O8bAqMW8/OgVh+Pe0mi9V6ee2oCr4OL6bA6\n"
          "wWUfeGe8M9lNoqjexTYgBdQyx8Awj7vuIvgevSSDnVjQoZqzHe29\n"
          "-----END CERTIFICATE-----\n"_s);
   }
};
} // namespace com::example::crypto::keys

SRISHTI_MAIN(com::example::crypto::keys::KeyStoreDemo)
