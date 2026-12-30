// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Unicode: normalization (NFC / NFD).
//
// The `unicode` module adds full Unicode text processing on top of String. A
// key service is normalization: the same accented text can be encoded as one
// precomposed code point (NFC) or as a base letter plus combining marks (NFD).
// String equality is code-unit based, so the two encodings are *not* equal until
// you normalize them to a common form -- the same role ICU's Normalizer plays.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/unicode/Normalizer.hpp"

using com::srishticpp::unicode::Normalizer;
// lang namespace: String, System and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::unicode {

class NormalizeDemo {
public:
   static void main(sunused const Array<String>& args) {
      String nfc(u8"é"_s);               // 'é' precomposed (NFC, U+00E9)
      String nfd = Normalizer::toNFD(nfc); // 'e' + combining acute  (U+0065 U+0301)

      System::out.println("raw equal?     = "_s + (nfc == nfd));
      System::out.println("NFC(nfd)==nfc  = "_s + (Normalizer::toNFC(nfd) == nfc));
      System::out.println("NFD(nfc)==nfd  = "_s + (Normalizer::toNFD(nfc) == nfd));

      // Round-tripping through either form is stable and idempotent.
      String       text(u8"Telugu: తెలుగు, café, Straße"_s);
      const String textNfc = Normalizer::toNFC(text);
      System::out.println("NFC stable?    = "_s + (Normalizer::toNFC(textNfc) == textNfc));
      System::out.println("NFD->NFC==NFC  = "_s + (Normalizer::toNFC(Normalizer::toNFD(text)) == textNfc));
   }
};
} // namespace com::example::unicode

SRISHTI_MAIN(com::example::unicode::NormalizeDemo)
