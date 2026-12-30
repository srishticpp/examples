// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Page: measuring a tab page to a fixed height whatever its content asks.
#include "com/example/ui/animation/Page.hpp"

namespace com::example::ui::animation {

Page::Page(SafePointer<Component> content) : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
}

Page::Page(snull) : Container(null), mData(null) {
}

Size Page::onMeasure(Constraints constraints) {
   attach();
   const Size asked = mData->dContent ? mData->dContent->measure(Constraints(0.0_sd, constraints.maximumWidth(),
                                                                             0.0_sd, PAGE_HEIGHT)) : Size();

   return(constraints.constrain(Size(asked.width(), PAGE_HEIGHT)));
}

void Page::onArrange(Rectangle localBounds) {
   attach();
   if (mData->dContent) {
      mData->dContent->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
   }
}

void Page::attach() {
   // Added at the first layout: a container takes children once a handle owns it.
   if (mData->dContent && childCount() == 0_si) {
      addChild(mData->dContent);
   }
}
} // namespace com::example::ui::animation
