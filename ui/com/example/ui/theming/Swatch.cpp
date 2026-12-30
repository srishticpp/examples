// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Swatch: measuring and painting one theme colour token.
#include "com/example/ui/theming/Swatch.hpp"

namespace com::example::ui::theming {

Swatch::Swatch(ThemeColorToken token, String name) : mData(SafePointer<Data>::create()) {
   mData->dToken = token;
   mData->dName  = name;
}

Swatch::Swatch(snull) : Component(null), mData(null) {
}

Size Swatch::onMeasure(Constraints constraints) {
   const TextLayout layout = TextLayout::shape(mData->dName, ThemeManager::theme().font());

   return(constraints.constrain(Size(layout.metrics().advance() + 34.0_sd, 22.0_sd)));
}

void Swatch::onPaint(Canvas& canvas) {
   const Theme     current = ThemeManager::theme();
   const Rectangle area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());
   const Rectangle chip(0.0_sd, 3.0_sd, 24.0_sd, 16.0_sd);

   canvas.fillRoundedRectangle(chip, CornerRadius(4.0_sd),
                               Paint(current.color(mData->dToken)));
   canvas.strokeRectangle(Rectangle(chip.x() + 0.5_sd, chip.y() + 0.5_sd,
                                    chip.width() - 1.0_sd, chip.height() - 1.0_sd),
                          Pen(current.color(ThemeColorToken::BORDER), 1.0_sd));

   const TextLayout layout = TextLayout::shape(mData->dName, current.font());

   canvas.drawText(layout,
                   Point(30.0_sd,
                         (area.height() - layout.metrics().lineHeight()) / 2.0_sd +
                         layout.metrics().ascent()),
                   Paint(current.color(ThemeColorToken::TEXT)));
}
} // namespace com::example::ui::theming
