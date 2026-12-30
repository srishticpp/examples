// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: an application's own control, described to markup the way the framework's are.
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_REGISTRY_RATING_HPP
#define COM_EXAMPLE_UIMARKUP_REGISTRY_RATING_HPP

#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/Control.hpp"

namespace com::example::uimarkup::registry {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/// A star rating from 0 to its maximum. setStars checks the maximum, so markup must apply the maximum first.
class Rating : public com::srishticpp::ui::control::Control {
public:
   sint stars() const {
      return(mStars);
   }

   void setStars(sint value) {
      if (value < 0_si || value > mMaximum) {
         throw IllegalArgumentException(String::format("Stars out of range [stars={}, maximum={}]"_s, value,
                                                       mMaximum));
      }
      mStars = value;
   }

   sint maximum() const {
      return(mMaximum);
   }

   void setMaximum(sint value) {
      mMaximum = value;
   }

private:
   sint mStars   = 0_si;
   sint mMaximum = 5_si;
};
} // namespace com::example::uimarkup::registry

#endif // COM_EXAMPLE_UIMARKUP_REGISTRY_RATING_HPP
