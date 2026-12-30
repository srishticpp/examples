// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / util: Base64 binary-to-text encoding.
//
// Base64 offers static encode/decode helpers modeled on java.util.Base64. The
// basic alphabet round-trips bytes to ASCII text and back; a URL-safe variant
// swaps '+' and '/' for '-' and '_' so the result is safe in URLs.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/util/Base64.hpp"

using com::srishticpp::util::Base64;
// lang namespace: String, System, Array and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::util {

class Base64Demo {
public:
   static void main(sunused const Array<String>& args) {
      String message = "Srishti SDK"_s;

      // Encode bytes to text, then decode back to the original bytes.
      String encoded = Base64::encode(message.getBytes());
      String decoded(Base64::decode(encoded));

      System::out.println("plain   = "_s + message);
      System::out.println("base64  = "_s + encoded);
      System::out.println("decoded = "_s + decoded);
      System::out.println("matches = "_s + decoded.equals(message));
   }
};
} // namespace com::example::util

SRISHTI_MAIN(com::example::util::Base64Demo)
