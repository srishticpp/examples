// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the validation-state phrases InputValidationDemo prints.
#include "com/example/ui/text/StateNames.hpp"

namespace com::example::ui::text {

String StateNames::of(ValidationState state) {
   switch (state) {
   case ValidationState::INVALID:
      return("invalid"_s);

   case ValidationState::INTERMEDIATE:
      return("on the way to a value"_s);

   case ValidationState::ACCEPTABLE:
   default:
      return("acceptable"_s);
   }
}
} // namespace com::example::ui::text
