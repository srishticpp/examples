// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Plate: measuring to a fixed size and painting in the theme's raised surface and input border.
#include "com/example/ui/windows/Plate.hpp"

namespace com::example::ui::windows {

Plate::Plate(sdouble width, sdouble height, sbool filled) : mData(SafePointer<Data>::create()) {
   mData->dWidth  = width;
   mData->dHeight = height;
   mData->dFilled = filled;
}

Size Plate::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(mData->dWidth, mData->dHeight)));
}

void Plate::onPaint(Canvas& canvas) {
   const Rectangle    area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());
   const theme::Theme current = theme::ThemeManager::theme();

   if (mData->dFilled) {
      canvas.fillRoundedRectangle(area, CornerRadius(10.0_sd),
                                  Paint(current.color(theme::ThemeColorToken::RAISED_SURFACE)));
   }
   canvas.strokeRoundedRectangle(area, CornerRadius(10.0_sd),
                                 Pen(current.color(theme::ThemeColorToken::TEXT_INPUT_BORDER), 1.0_sd));
}
} // namespace com::example::ui::windows
