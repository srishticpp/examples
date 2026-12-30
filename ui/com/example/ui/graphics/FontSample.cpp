// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: a line of sample text ScenePlayground sets in whichever font its combo box picks; implementation.
#include "com/example/ui/graphics/FontSample.hpp"

namespace com::example::ui::graphics {

FontSample::FontSample() : Component(), mData(SafePointer<Data>::create()) {
}

void FontSample::setFont(Font value) {
   mData->dFont = value;
   invalidateMeasure();
   invalidatePaint();
}

Size FontSample::onMeasure(Constraints constraints) {
   const TextLayout line = TextLayout::shape(SAMPLE, mData->dFont);

   return(constraints.constrain(Size(line.metrics().advance(), line.metrics().lineHeight() + 8.0_sd)));
}

void FontSample::onPaint(Canvas& canvas) {
   const TextLayout line = TextLayout::shape(SAMPLE, mData->dFont);

   canvas.drawText(line, Point(0.0_sd, 4.0_sd + line.metrics().ascent()),
                   Paint(theme::ThemeManager::theme().color(theme::ThemeColorToken::TEXT)));
}
} // namespace com::example::ui::graphics
