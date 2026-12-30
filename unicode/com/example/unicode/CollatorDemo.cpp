// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Unicode: locale-aware ordering with Collator.
//
// Collator compares strings the way a human dictionary would, not by raw byte
// value -- the C++ analogue of ICU's / java.text.Collator. Accented letters sort
// next to their base letter and case differences can be treated as minor, so
// "café" and "cafe" order sensibly. Here we use the collator's comparison result
// to sort a fixed list with a simple selection sort.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/unicode/Collator.hpp"

using com::srishticpp::unicode::Collator;
// lang namespace: String, System, Array and the primitive types.
using namespace com::srishticpp::lang;

namespace com::example::unicode {

class CollatorDemo {
public:
   static void main(sunused const Array<String>& args) {
      Collator collator = Collator::root();

      // A few pairwise comparisons (sign only -- exact magnitudes vary by version).
      System::out.println("compare(apple, banana) < 0 = "_s
                          + (collator.compare("apple"_s, "banana"_s) < 0));
      System::out.println("compare(cafe, cafe) == 0   = "_s
                          + (collator.compare("cafe"_s, "cafe"_s) == 0));

      // Sort a fixed list using the collator's ordering (selection sort).
      Array<String> words = Array<String>::of("banana"_s,
                                              u8"café"_s,
                                              "apple"_s,
                                              "Cherry"_s,
                                              "cafe"_s);

      for (sint i = 0; i < words.length(); ++i) {
         sint min = i;
         for (sint j = i + 1; j < words.length(); ++j) {
            if (collator.compare(words[j], words[min]) < 0) {
               min = j;
            }
         }
         if (min != i) {
            String tmp = words[i];
            words[i]   = words[min];
            words[min] = tmp;
         }
      }

      System::out.println("sorted order:"_s);
      for (sint i = 0; i < words.length(); ++i) {
         System::out.println("  "_s + words[i]);
      }
   }
};
} // namespace com::example::unicode

SRISHTI_MAIN(com::example::unicode::CollatorDemo)
