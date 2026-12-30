// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: generating a symmetric key with KeyGenerator.
//
// KeyGenerator produces random SecretKey values for a named algorithm. Here we
// generate an AES key; calling init(128) selects the key size in bits. The key
// bytes are random, so we print only the algorithm, format and length to keep
// the output deterministic. Java analogy: javax.crypto.KeyGenerator.
#include "com/srishticpp/crypto/KeyGenerator.hpp"
#include "com/srishticpp/crypto/SecretKey.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::crypto;
using namespace com::srishticpp::lang;

namespace com::example::crypto::keys {

/// Generates a fresh AES key and prints its algorithm, format and length.
class KeyGeneratorDemo {
public:
   static void main(sunused const Array<String>& args) {
      KeyGenerator generator = KeyGenerator::getInstance("AES"_s);

      // Select a 128-bit key (16 bytes). The default for AES would be 256 bits.
      generator.init(128_si);
      SecretKey key = generator.generateKey();

      System::out.println("generator   = "_s + generator.toString());
      System::out.println("algorithm   = "_s + key.getAlgorithm());
      System::out.println("format      = "_s + key.getFormat());
      System::out.println("key length  = "_s + key.getEncoded().length() + " bytes"_s);
   }
};
} // namespace com::example::crypto::keys

SRISHTI_MAIN(com::example::crypto::keys::KeyGeneratorDemo)
