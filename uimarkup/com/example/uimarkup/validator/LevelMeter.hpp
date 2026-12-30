// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: an application's own control, which an application's own markup validator knows.
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_VALIDATOR_LEVELMETER_HPP
#define COM_EXAMPLE_UIMARKUP_VALIDATOR_LEVELMETER_HPP

#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Control.hpp"

namespace com::example::uimarkup::validator {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/// A meter of lit segments: a level from 0 to its segment count. setLevel checks the count, so markup applies the
/// count first.
class LevelMeter : public com::srishticpp::ui::control::Control {
public:
   sint level() const {
      return(mLevel);
   }

   void setLevel(sint value) {
      if (value < 0_si || value > mSegments) {
         throw IllegalArgumentException(String::format("Level out of range [level={}, segments={}]"_s, value,
                                                       mSegments));
      }
      mLevel = value;
   }

   sint segments() const {
      return(mSegments);
   }

   void setSegments(sint value) {
      mSegments = value;
   }

private:
   sint mLevel    = 0_si;
   sint mSegments = 8_si;
};
} // namespace com::example::uimarkup::validator

#endif // COM_EXAMPLE_UIMARKUP_VALIDATOR_LEVELMETER_HPP
