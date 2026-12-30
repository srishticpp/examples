// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of FixedBox; FixedBox.hpp says what it is for.
#include "com/example/ui/controls/FixedBox.hpp"

namespace com::example::ui::controls {

FixedBox::FixedBox() : Container(), mData(SafePointer<Data>::create()) {
}

SafePointer<Component> FixedBox::of(SafePointer<Component> child, sdouble width, sdouble height) {
   SafePointer<FixedBox> box = SafePointer<FixedBox>::create();

   box->mData->dChild  = child;
   box->mData->dWidth  = width;
   box->mData->dHeight = height;
   box->addChild(child);
   return(SafePointer<Component>(box));
}

Size FixedBox::onMeasure(Constraints constraints) {
   // A row measures its children with no limit on the free axis: name a size then.
   const sdouble openWidth  = constraints.hasBoundedWidth() ? constraints.maximumWidth() : 640.0_sd;
   const sdouble openHeight = constraints.hasBoundedHeight() ? constraints.maximumHeight() : 480.0_sd;
   const Size    wanted(mData->dWidth > 0.0_sd ? mData->dWidth : openWidth,
                        mData->dHeight > 0.0_sd ? mData->dHeight : openHeight);
   const Size size = constraints.constrain(wanted);

   (void)mData->dChild->measure(Constraints::tight(size));
   return(size);
}

void FixedBox::onArrange(Rectangle localBounds) {
   mData->dChild->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}
} // namespace com::example::ui::controls
