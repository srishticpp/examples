// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: a keyed message authentication code (HMAC).
//
// Mac computes a keyed hash that proves both integrity and authenticity: only a
// holder of the secret key can produce or verify the tag. We use HMAC-SHA256
// with the RFC 4231 test key/message so the output is a known vector. Java
// analogy: javax.crypto.Mac.
#include "com/srishticpp/crypto/Mac.hpp"
#include "com/srishticpp/crypto/SecretKey.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/HexFormat.hpp"

using namespace com::srishticpp::crypto;
using namespace com::srishticpp::lang;
using com::srishticpp::util::HexFormat;

namespace com::example::crypto::digest {

/// Computes an HMAC-SHA256 tag over a message with a secret key.
class MacDemo {
public:
   static void main(sunused const Array<String>& args) {
      // RFC 4231 test case 1: 20 bytes of 0x0b as the key.
      DynamicArray<subyte> keyBytesBuffer(20_si);

      for (sint i = 0_si; i < 20_si; ++i) {
         keyBytesBuffer.add(0x0b_sub);
      }
      Array<subyte> keyBytes = keyBytesBuffer.releaseAsArray();
      SecretKey     key      = SecretKey::of("HmacSHA256"_s, keyBytes);

      Mac mac = Mac::getInstance("HmacSHA256"_s);
      mac.init(key);

      const String        message = "Hi There"_s;
      const Array<subyte> tag     = mac.doFinal(message.getBytes());

      System::out.println("algorithm = "_s + mac.getAlgorithm());
      System::out.println("mac length = "_s + mac.getMacLength() + " bytes"_s);
      System::out.println("message   = "_s + message);
      System::out.println("HMAC      = "_s + HexFormat::of().formatHex(tag));
      // Known HMAC-SHA256 = b0344c61...2e32cff7
   }
};
} // namespace com::example::crypto::digest

SRISHTI_MAIN(com::example::crypto::digest::MacDemo)
