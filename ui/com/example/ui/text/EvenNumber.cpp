// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the even-number rule InputValidationDemo writes as functions.
#include "com/example/ui/text/EvenNumber.hpp"

#include "com/srishticpp/lang/Long.hpp"

namespace com::example::ui::text {

ValidationState EvenNumber::judge(String text) {
   for (sint i = 0_si; i < text.length(); ++i) {
      const schar c = text.charAt(i);

      if (c < '0' || c > '9') {
         return(ValidationState::INVALID);
      }
   }
   if (text.length() > 15_si) {
      return(ValidationState::INVALID);   // past what a long holds
   }
   if (text.isEmpty() || Long::parseLong(text) % 2_sl != 0_sl) {
      return(ValidationState::INTERMEDIATE);
   }
   return(ValidationState::ACCEPTABLE);
}

String EvenNumber::finish(String text) {
   if (text.isEmpty()) {
      return("0"_s);
   }
   return(String::valueOf(Long::parseLong(text) + 1_sl));
}
} // namespace com::example::ui::text
