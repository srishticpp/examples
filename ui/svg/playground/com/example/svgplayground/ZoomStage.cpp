// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/ZoomStage.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::svgplayground {
ZoomStage::ZoomStage(Size content, sdouble zoom) : mData(SafePointer<Data>::create()) {
   mData->dContentSize = content;
   mData->dZoom        = zoom;
}

ZoomStage::ZoomStage(snull) : Container(null), mData(null) {
}

ZoomStage::~ZoomStage() = default;

void ZoomStage::setContent(SafePointer<Component> value) {
   clearChildren();
   addChild(value);
}

void ZoomStage::releaseContent() {
   clearChildren();
}

void ZoomStage::setZoom(sdouble value) {
   mData->dZoom = value;
   invalidateMeasure();
}

void ZoomStage::setContentSize(Size value) {
   mData->dContentSize = value;
   invalidateMeasure();
}

Size ZoomStage::zoomedSize() const {
   return(Size(mData->dContentSize.width() * mData->dZoom, mData->dContentSize.height() * mData->dZoom));
}

sbool ZoomStage::isNull() const {
   return(!mData);
}

Size ZoomStage::onMeasure(Constraints constraints) {
   const Size size = zoomedSize();

   for (sint i = 0_si; i < childCount(); ++i) {
      (void)childAt(i)->measure(Constraints(size.width(), size.width(), size.height(), size.height()));
   }
   return(constraints.constrain(size));
}

void ZoomStage::onArrange(Rectangle localBounds) {
   // The picture at exactly the zoomed size, whatever the stage was given: a
   // scroll view stretches its content to fill the viewport, and a picture
   // stretched with it would show no zoom at all. Centred when there is room.
   const Size    size = zoomedSize();
   const sdouble left = Math::max(0.0_sd, (localBounds.width() - size.width()) / 2.0_sd);
   const sdouble top  = Math::max(0.0_sd, (localBounds.height() - size.height()) / 2.0_sd);

   for (sint i = 0_si; i < childCount(); ++i) {
      childAt(i)->arrange(Rectangle(left, top, size.width(), size.height()));
   }
}
} // namespace com::example::svgplayground
