// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: cryptographically strong random bytes.
//
// SecureRandom (in the `security` package) is a CSPRNG suitable for generating
// keys, IVs, nonces and tokens -- never use a plain Random for security values.
// Here we fill a byte buffer and print it as hex and base64. Java analogy:
// java.security.SecureRandom.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/security/SecureRandom.hpp"
#include "com/srishticpp/util/Base64.hpp"
#include "com/srishticpp/util/HexFormat.hpp"

using com::srishticpp::security::SecureRandom;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::util;

namespace com::example::crypto::random {

/// Draws cryptographically strong random bytes and a seed.
class SecureRandomDemo {
public:
   static void main(sunused const Array<String>& args) {
      SecureRandom random;

      // Fill 16 random bytes (128 bits) -- a typical nonce/token size.
      Array<subyte> bytes = Array<subyte>::filled(16_si, subyte());

      random.nextBytes(bytes);

      System::out.println("random bytes (hex)    = "_s + HexFormat::of().formatHex(bytes));
      System::out.println("random bytes (base64) = "_s + Base64::encode(bytes));

      // generateSeed() returns high-entropy seed material from the OS.
      const Array<subyte> seed = random.generateSeed(8_si);
      System::out.println("seed (hex)            = "_s + HexFormat::of().formatHex(seed));
   }
};
} // namespace com::example::crypto::random

SRISHTI_MAIN(com::example::crypto::random::SecureRandomDemo)
