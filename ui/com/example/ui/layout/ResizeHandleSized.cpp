// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// ResizeHandleSized: a pane that measures to the extent it was last told.
#include "com/example/ui/layout/ResizeHandleSized.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::layout {

SafePointer<ResizeHandleSized> ResizeHandleSized::of(SafePointer<Component> content, Orientation axis,
                                                     sdouble extent) {
   SafePointer<ResizeHandleSized> sized = SafePointer<ResizeHandleSized>::create(content, axis, extent);

   sized->addChild(content);
   return(sized);
}

ResizeHandleSized::ResizeHandleSized(SafePointer<Component> content, Orientation axis, sdouble extent)
   : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
   mData->dAxis    = axis;
   mData->dExtent  = extent;
}

ResizeHandleSized::ResizeHandleSized(snull value) : Container(value), mData(null) {
}

sdouble ResizeHandleSized::extent() const {
   return(mData->dExtent);
}

void ResizeHandleSized::setExtent(sdouble value) {
   mData->dExtent = Math::max(48.0_sd, value);
   invalidateMeasure();
}

Size ResizeHandleSized::onMeasure(Constraints constraints) {
   const Size wanted = mData->dContent->measure(constraints);

   return(constraints.constrain(mData->dAxis == Orientation::VERTICAL ?
                                Size(wanted.width(), mData->dExtent) :
                                Size(mData->dExtent, wanted.height())));
}

void ResizeHandleSized::onArrange(Rectangle localBounds) {
   mData->dContent->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
}
} // namespace com::example::ui::layout
