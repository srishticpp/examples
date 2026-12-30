// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: authenticated encryption with AES-GCM.
//
// AES/GCM/NoPadding is an AEAD cipher: it encrypts AND authenticates, appending
// a 16-byte tag that detects any tampering on decrypt. GCM requires a unique IV
// per message (never reuse an IV with the same key) supplied via a
// GCMParameterSpec. Here we encrypt a fixed plaintext and decrypt it back to
// prove the round-trip. Java analogy: javax.crypto.Cipher with
// GCMParameterSpec.
#include "com/srishticpp/crypto/Cipher.hpp"
#include "com/srishticpp/crypto/GCMParameterSpec.hpp"
#include "com/srishticpp/crypto/KeyGenerator.hpp"
#include "com/srishticpp/crypto/SecretKey.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/security/SecureRandom.hpp"
#include "com/srishticpp/util/HexFormat.hpp"

using namespace com::srishticpp::crypto;
using namespace com::srishticpp::lang;
using com::srishticpp::security::SecureRandom;
using com::srishticpp::util::HexFormat;

namespace com::example::crypto::cipher {

/// Encrypts and decrypts a message with AES-GCM, an authenticated cipher.
class CipherAesGcmDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A random 256-bit AES key and a fresh random 12-byte IV (96 bits is the
      // recommended GCM nonce size).
      KeyGenerator generator = KeyGenerator::getInstance("AES"_s);
      SecretKey    key       = generator.generateKey();

      SecureRandom  random;
      Array<subyte> iv = Array<subyte>::filled(12_si, subyte());

      random.nextBytes(iv);
      GCMParameterSpec params(128_si, iv); // 128-bit authentication tag

      const String plaintext = "authenticated encryption"_s;
      System::out.println("plaintext  = "_s + plaintext);

      // Encrypt: ciphertext = encrypted bytes followed by the 16-byte GCM tag.
      Cipher encrypt = Cipher::getInstance("AES/GCM/NoPadding"_s);
      encrypt.init(Cipher::ENCRYPT_MODE, key, params);
      const Array<subyte> ciphertext = encrypt.doFinal(plaintext.getBytes());
      System::out.println("ciphertext = "_s + HexFormat::of().formatHex(ciphertext));

      // Decrypt with the same key and IV; a bad tag would throw on doFinal.
      Cipher decrypt = Cipher::getInstance("AES/GCM/NoPadding"_s);
      decrypt.init(Cipher::DECRYPT_MODE, key, params);
      const Array<subyte> recovered = decrypt.doFinal(ciphertext);
      const String        roundTrip = String(recovered, Charset::UTF_8);

      System::out.println("recovered  = "_s + roundTrip);
      System::out.println("round-trip equals original = "_s + roundTrip.equals(plaintext));
   }
};
} // namespace com::example::crypto::cipher

SRISHTI_MAIN(com::example::crypto::cipher::CipherAesGcmDemo)
