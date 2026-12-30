// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// FrameStats: timing frames against System::nanoTime and counting the late ones.
#include "com/example/ui/animation/FrameStats.hpp"

#include "com/example/ui/animation/Stage.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::ui::animation {

struct FrameStats::Data {
   slong   dLastNanos{ 0_sl };
   sdouble dFrameMillis{ 0.0_sd };
   sint    dFrames{ 0_si };
   sint    dLate{ 0_si };
};

FrameStats::FrameStats() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

FrameStats::FrameStats(snull) : DefaultObject(null), mData(null) {
}

FrameStats::~FrameStats() = default;

sbool FrameStats::isNull() const {
   return(!mData);
}

FrameStats FrameStats::clone() const {
   FrameStats copy;

   copy.mData = SafePointer<Data>::create(mData.get());
   return(copy);
}

sdouble FrameStats::getFrameMillis() const {
   return(mData->dFrameMillis);
}

sint FrameStats::getFrames() const {
   return(mData->dFrames);
}

sint FrameStats::getLate() const {
   return(mData->dLate);
}

void FrameStats::setLastNanos(slong value) {
   mData->dLastNanos = value;
}

void FrameStats::reset() {
   mData->dLastNanos   = 0_sl;
   mData->dFrameMillis = 0.0_sd;
   mData->dFrames      = 0_si;
   mData->dLate        = 0_si;
}

void FrameStats::note() {
   const slong now = System::nanoTime();

   if (mData->dLastNanos != 0_sl) {
      mData->dFrameMillis = static_cast<sdouble>(now - mData->dLastNanos) / 1000000.0_sd;
      if (mData->dFrameMillis > Stage::LATE_MILLIS) {
         ++mData->dLate;
      }
   }
   mData->dLastNanos = now;
   ++mData->dFrames;
}
} // namespace com::example::ui::animation
