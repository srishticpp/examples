// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/PaintClock.hpp"

#include "com/srishticpp/lang/System.hpp"

namespace com::example::svgplayground {
PaintClock::PaintClock(SafePointer<Component> view) : mData(SafePointer<Data>::create()) {
   view.requireNonNull("view");
   mData->dView = view;
   setLayoutParameters(layoutParameters().withGrow(1.0_sd).withShrink(1.0_sd));
}

PaintClock::PaintClock(snull) : Container(null), mData(null) {
}

PaintClock::~PaintClock() = default;

slong PaintClock::lastPaintNanos() const {
   return(mData->dLast);
}

sbool PaintClock::isNull() const {
   return(!mData || Container::isNull());
}

Size PaintClock::onMeasure(Constraints constraints) {
   attach();
   return(mData->dView->measure(constraints));
}

void PaintClock::onArrange(Rectangle localBounds) {
   attach();
   mData->dView->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}

void PaintClock::onPaint(Canvas& canvas) {
   const slong start = System::nanoTime();

   Container::onPaint(canvas);
   // Recorded, never shown from here: a change made on a paint asks for another.
   mData->dLast = System::nanoTime() - start;
}

void PaintClock::attach() {
   // Added at the first layout rather than in the constructor: a container
   // takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(mData->dView);
   }
}
} // namespace com::example::svgplayground
