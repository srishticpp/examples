// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / crypto: hashing with a MessageDigest.
//
// MessageDigest (in the `security` package) computes a one-way cryptographic
// hash. SHA-256 over the fixed input "abc" produces a well-known test vector,
// so the output is deterministic. Java analogy: java.security.MessageDigest.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/security/MessageDigest.hpp"
#include "com/srishticpp/util/HexFormat.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::security::MessageDigest;
using com::srishticpp::util::HexFormat;

namespace com::example::crypto::digest {

/// Hashes a message with SHA-256 and prints the digest in hex.
class MessageDigestDemo {
public:
   static void main(sunused const Array<String>& args) {
      MessageDigest sha256 = MessageDigest::getInstance("SHA-256"_s);

      const String        input  = "abc"_s;
      const Array<subyte> digest = sha256.digest(input.getBytes());

      System::out.println("algorithm = "_s + sha256.getAlgorithm());
      System::out.println("input     = "_s + input);
      System::out.println("SHA-256   = "_s + HexFormat::of().formatHex(digest));
      // Known SHA-256("abc") = ba7816bf...f20015ad
   }
};
} // namespace com::example::crypto::digest

SRISHTI_MAIN(com::example::crypto::digest::MessageDigestDemo)
