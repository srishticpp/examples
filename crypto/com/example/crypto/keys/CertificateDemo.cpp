// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: parsing an X.509 certificate.
//
// CertificateFactory parses encoded certificates; X509Certificate exposes the
// X.509-specific fields (subject, issuer, serial, subject alternative names).
// Here we parse a bundled self-signed PEM and print its identity -- the same
// step a TLS client performs when it inspects a server's certificate. Java
// analogy: java.security.cert.CertificateFactory / X509Certificate.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/security/CertificateFactory.hpp"
#include "com/srishticpp/security/X509Certificate.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::security;

namespace com::example::crypto::keys {

/// Parses a bundled X.509 certificate and prints its identity.
class CertificateDemo {
public:
   static void main(sunused const Array<String>& args) {
      const Array<subyte> pem = demoCertificatePem().getBytes(Charset::UTF_8);

      // generateCertificate validates and decodes; X509Certificate::of gives the
      // X.509 view of the same bytes.
      CertificateFactory factory = CertificateFactory::getInstance("X.509"_s);

      System::out.println("factory type = "_s + factory.getType());

      X509Certificate cert = X509Certificate::of(pem);
      System::out.println("type    = "_s + cert.getType());
      System::out.println("subject = "_s + cert.getSubjectName());
      System::out.println("issuer  = "_s + cert.getIssuerName());
      System::out.println("serial  = "_s + cert.getSerialNumberHex());

      const Array<String> sans = cert.getSubjectAlternativeNames();
      System::out.println("subject alt names = "_s + sans.length());
      for (sint i = 0_si; i < sans.length(); ++i) {
         System::out.println("  - "_s + sans[i]);
      }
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

SRISHTI_MAIN(com::example::crypto::keys::CertificateDemo)
