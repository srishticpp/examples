// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti uimarkup: the meter view's controller.

#include "com/example/uimarkup/validator/MeterController.hpp"

namespace com::example::uimarkup::validator {
struct MeterController::Data {
   SafePointer<LevelMeter> dMeter { null };
};

MeterController::MeterController()
   : mData(SafePointer<Data>::create()) {
}

SafePointer<LevelMeter> MeterController::meter() const {
   return(mData->dMeter);
}

void MeterController::setMeter(SafePointer<LevelMeter> meter) {
   mData->dMeter = meter;
}

void MeterController::raise() {
   SafePointer<LevelMeter> meter = mData->dMeter;

   if (!meter.isNull() && meter->level() < meter->segments()) {
      meter->setLevel(meter->level() + 1_si);
   }
}
} // namespace com::example::uimarkup::validator
