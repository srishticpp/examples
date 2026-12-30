// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: AES-CBC encryption from a raw key + IV.
//
// When you already hold raw key bytes (derived from a password, read from a
// keystore, exchanged out of band), wrap them in a SecretKeySpec instead of
// generating a fresh key. CBC mode also needs an initialization vector, supplied
// as an IvParameterSpec -- use a fresh random IV per message in production; this
// demo fixes the key and IV so the output is reproducible. Unlike GCM, CBC is
// not authenticated, so pair it with a MAC in real use. Java analogy:
// javax.crypto.Cipher with SecretKeySpec + IvParameterSpec.
#include "com/srishticpp/crypto/Cipher.hpp"
#include "com/srishticpp/crypto/IvParameterSpec.hpp"
#include "com/srishticpp/crypto/SecretKeySpec.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Charset.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/HexFormat.hpp"

using namespace com::srishticpp::crypto;
using namespace com::srishticpp::lang;
using com::srishticpp::util::HexFormat;

namespace com::example::crypto::cipher {

/// Encrypts and decrypts a message with AES in CBC mode and PKCS5 padding.
class CipherAesCbcDemo {
public:
   static void main(sunused const Array<String>& args) {
      // A fixed 128-bit key and 128-bit IV (16 bytes each) so the run is deterministic.
      DynamicArray<subyte> keyBytesBuffer(16_si);
      DynamicArray<subyte> ivBuffer(16_si);

      for (sint i = 0_si; i < 16_si; ++i) {
         keyBytesBuffer.add(static_cast<subyte>(i));
         ivBuffer.add(static_cast<subyte>(16_si - i));
      }
      Array<subyte> keyBytes = keyBytesBuffer.releaseAsArray();
      Array<subyte> iv       = ivBuffer.releaseAsArray();

      // Rebuild a usable AES key from the raw bytes.
      SecretKeySpec   key(keyBytes, "AES"_s);
      IvParameterSpec params(iv);

      const String plaintext = "attack at dawn"_s;
      System::out.println("plaintext  = "_s + plaintext);

      Cipher encrypt = Cipher::getInstance("AES/CBC/PKCS5Padding"_s);
      encrypt.init(Cipher::ENCRYPT_MODE, key, params);
      const Array<subyte> ciphertext = encrypt.doFinal(plaintext.getBytes());
      System::out.println("ciphertext = "_s + HexFormat::of().formatHex(ciphertext));

      Cipher decrypt = Cipher::getInstance("AES/CBC/PKCS5Padding"_s);
      decrypt.init(Cipher::DECRYPT_MODE, key, params);
      const Array<subyte> recovered = decrypt.doFinal(ciphertext);
      const String        roundTrip = String(recovered, Charset::UTF_8);

      System::out.println("recovered  = "_s + roundTrip);
      System::out.println("round-trip equals original = "_s +
                          roundTrip.equals(plaintext));
   }
};
} // namespace com::example::crypto::cipher

SRISHTI_MAIN(com::example::crypto::cipher::CipherAesCbcDemo)
