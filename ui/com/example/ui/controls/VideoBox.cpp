// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of VideoBox; VideoBox.hpp says what it is for.
#include "com/example/ui/controls/VideoBox.hpp"

namespace com::example::ui::controls {

VideoBox::VideoBox() : Container(), mData(SafePointer<Data>::create()) {
}

SafePointer<Component> VideoBox::of(SafePointer<Component> child) {
   SafePointer<VideoBox> box = SafePointer<VideoBox>::create();

   box->mData->dChild = child;
   box->addChild(child);
   return(SafePointer<Component>(box));
}

Size VideoBox::onMeasure(Constraints constraints) {
   const sdouble width = constraints.hasBoundedWidth() ? constraints.maximumWidth() : FIELD_WIDTH;
   const Size    size  = constraints.constrain(Size(width, VIDEO_HEIGHT));

   (void)mData->dChild->measure(Constraints::tight(size));
   return(size);
}

void VideoBox::onArrange(Rectangle localBounds) {
   mData->dChild->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}
} // namespace com::example::ui::controls
