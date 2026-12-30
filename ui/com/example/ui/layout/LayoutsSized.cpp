// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// LayoutsSized: measuring and arranging a fixed-height box around one child.
#include "com/example/ui/layout/LayoutsSized.hpp"

namespace com::example::ui::layout {

LayoutsSized::LayoutsSized(SafePointer<Component> content, sdouble height) : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
   mData->dHeight  = height;
}

LayoutsSized::LayoutsSized(snull) : Container(null), mData(null) {
}

Size LayoutsSized::onMeasure(Constraints constraints) {
   attach();

   const Size asked = mData->dContent ? mData->dContent->measure(Constraints(0.0_sd,
                                                                             constraints.maximumWidth(),
                                                                             0.0_sd, mData->dHeight)) : Size();

   return(constraints.constrain(Size(asked.width(), mData->dHeight)));
}

void LayoutsSized::onArrange(Rectangle localBounds) {
   attach();
   if (mData->dContent) {
      mData->dContent->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(),
                                         localBounds.height()));
   }
}

void LayoutsSized::attach() {
   if (mData->dContent && childCount() == 0_si) {
      addChild(mData->dContent);
   }
}
} // namespace com::example::ui::layout
