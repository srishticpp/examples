// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: how Painted lays its three copies of the picture across its bounds.
#include "com/example/ui/graphics/Painted.hpp"

namespace com::example::ui::graphics {

Painted::Painted(Image image) : mData(SafePointer<Data>::create()) {
   mData->dImage = image;
}

Painted::Painted(snull) : Component(null), mData(null) {
}

Size Painted::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(600.0_sd, 120.0_sd)));
}

void Painted::onPaint(Canvas& canvas) {
   const Rectangle area = Rectangle(0.0_sd, 0.0_sd, bounds().width(), bounds().height());

   for (sint i = 0_si; i < 3_si; ++i) {
      // Opacity is the canvas's, not the image's: the same pixels, drawn
      // through at a third, two thirds, and all of it.
      canvas.drawImage(mData->dImage,
                       Rectangle(area.x() + static_cast<sdouble>(i) * 190.0_sd + 8.0_sd,
                                 area.y() + 8.0_sd, 176.0_sd, 99.0_sd),
                       0.33_sd + static_cast<sdouble>(i) * 0.335_sd);
   }
}
} // namespace com::example::ui::graphics
