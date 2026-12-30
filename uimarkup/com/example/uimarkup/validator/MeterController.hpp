// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: the controller a meter view names, which only an application's own validator can check.
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_VALIDATOR_METERCONTROLLER_HPP
#define COM_EXAMPLE_UIMARKUP_VALIDATOR_METERCONTROLLER_HPP

#include "com/example/uimarkup/validator/LevelMeter.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"

namespace com::example::uimarkup::validator {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * The meter view's controller: injection point `meter`, handler `raise`. The SDK's srishti-markup has never heard of
 * it, so it can check a view naming it only partially; MeterValidator registers it, and checks the view completely.
 */
class MeterController : public DefaultObject {
public:
   MeterController();

   /// Injection point `meter`.
   SafePointer<LevelMeter> meter() const;

   /// Sets injection point `meter`.
   void setMeter(SafePointer<LevelMeter> meter);

   /// Handler of Raise: lights one more segment.
   void raise();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::validator

#endif // COM_EXAMPLE_UIMARKUP_VALIDATOR_METERCONTROLLER_HPP
