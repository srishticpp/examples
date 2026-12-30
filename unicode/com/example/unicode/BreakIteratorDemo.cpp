// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Unicode: text segmentation with BreakIterator.
//
// BreakIterator is the unified facade over Unicode's boundary engines -- the
// C++ counterpart of ICU's BreakIterator. It finds the boundaries between
// graphemes (user-perceived characters), words, lines, or sentences, so you can
// split or count text the way a human would, not the way raw bytes fall. Note
// that "é" written as base+combining mark is a single grapheme even though it is
// two code points and three UTF-8 bytes.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/unicode/BreakIterator.hpp"
#include "com/srishticpp/unicode/boundary/BoundaryKind.hpp"

using com::srishticpp::unicode::BreakIterator;
namespace boundary = com::srishticpp::unicode::boundary;
// lang namespace: String, System, Array and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::unicode {

class BreakIteratorDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Word segmentation over a fixed sentence.
      printSegments("words:"_s, boundary::BoundaryKind::Word, "Hello, brave new world!"_s);

      // Grapheme segmentation: "café" with a combining acute is 4 graphemes.
      printSegments("graphemes:"_s, boundary::BoundaryKind::Grapheme, u8"café"_s);
   }

private:
   static void printSegments(const String& label, boundary::BoundaryKind kind, const String& text) {
      Array<String> parts = BreakIterator::split(kind, text);

      System::out.println(label + " count = "_s + BreakIterator::count(kind, text));
      for (sint i = 0; i < parts.length(); ++i) {
         System::out.formatln("  [{}] '{}'"_s, i, parts[i]);
      }
   }
};
} // namespace com::example::unicode

SRISHTI_MAIN(com::example::unicode::BreakIteratorDemo)
