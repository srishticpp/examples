// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of PageAndSide; PageAndSide.hpp says what it is for.
#include "com/example/ui/controls/PageAndSide.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::controls {

PageAndSide::PageAndSide() : Container(), mData(SafePointer<Data>::create()) {
}

SafePointer<Component> PageAndSide::of(SafePointer<Component> page, SafePointer<Component> side) {
   SafePointer<PageAndSide> box = SafePointer<PageAndSide>::create();

   box->mData->dPage = page;
   box->mData->dSide = side;
   box->addChild(page);
   box->addChild(side);
   return(SafePointer<Component>(box));
}

Size PageAndSide::onMeasure(Constraints constraints) {
   const sdouble          width  = constraints.hasBoundedWidth() ? constraints.maximumWidth() : 1000.0_sd;
   const sdouble          height = constraints.hasBoundedHeight() ? constraints.maximumHeight() : 700.0_sd;
   const Size             size   = constraints.constrain(Size(width, height));
   const Array<Rectangle> placed = parts(size.width(), size.height());

   (void)mData->dPage->measure(Constraints::tight(Size(placed[0].width(), placed[0].height())));
   (void)mData->dSide->measure(Constraints::tight(Size(placed[1].width(), placed[1].height())));
   return(size);
}

void PageAndSide::onArrange(Rectangle localBounds) {
   const Array<Rectangle> placed = parts(localBounds.width(), localBounds.height());

   mData->dPage->arrange(placed[0]);
   mData->dSide->arrange(placed[1]);
}

Array<Rectangle> PageAndSide::parts(sdouble width, sdouble height) {
   if (width >= SIDE_WIDTH * 2.0_sd) {
      const sdouble pageWidth = Math::max(0.0_sd, width - SIDE_WIDTH - GAP);

      return(Array<Rectangle>::of(Rectangle(0.0_sd, 0.0_sd, pageWidth, height),
                                  Rectangle(pageWidth + GAP, 0.0_sd, width - pageWidth - GAP, height)));
   }
   const sdouble pageHeight = Math::floor(height * 0.55_sd);

   return(Array<Rectangle>::of(Rectangle(0.0_sd, 0.0_sd, width, pageHeight),
                               Rectangle(0.0_sd, pageHeight + GAP, width,
                                         Math::max(0.0_sd, height - pageHeight - GAP))));
}
} // namespace com::example::ui::controls
