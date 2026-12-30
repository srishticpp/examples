// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: a round, labelled disc ScenePlayground shows in its shaped and click-through windows; implementation.
#include "com/example/ui/graphics/Face.hpp"

namespace com::example::ui::graphics {

Face::Face(String words) : Component(), mData(SafePointer<Data>::create()) {
   mData->dWords = words;
}

void Face::onPaint(Canvas& canvas) {
   const Rectangle area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());
   const Path      disc = PathBuilder().addEllipse(Rectangle(2.0_sd, 2.0_sd, area.width() - 4.0_sd,
                                                             area.height() - 4.0_sd)).build();

   canvas.fillPath(disc, Paint(Brush::solid(Color::of(0.12_sd, 0.16_sd, 0.24_sd)), 0.92_sd));
   canvas.strokePath(disc, Pen(Color::of(0.95_sd, 0.6_sd, 0.1_sd), 3.0_sd));
   const TextLayout label = TextLayout::shape(mData->dWords, theme::ThemeManager::theme().font());

   canvas.drawText(label, Point((area.width() - label.metrics().advance()) / 2.0_sd,
                                area.height() / 2.0_sd + label.metrics().ascent() / 2.0_sd),
                   Paint(Color::of(1.0_sd, 1.0_sd, 1.0_sd)));
}
} // namespace com::example::ui::graphics
