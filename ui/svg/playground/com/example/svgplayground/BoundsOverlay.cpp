// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/BoundsOverlay.hpp"

#include "com/example/svgplayground/Placement.hpp"
#include "com/srishticpp/ui/graphics/Pen.hpp"
#include "com/srishticpp/ui/graphics/Stroke.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::graphics::Paint;
using com::srishticpp::ui::graphics::Pen;
using com::srishticpp::ui::graphics::Stroke;
using com::srishticpp::ui::theme::ThemeColorToken;
using com::srishticpp::ui::theme::ThemeManager;

BoundsOverlay::BoundsOverlay(Size content, Sizing sizing) : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
   mData->dSizing  = sizing;
}

BoundsOverlay::BoundsOverlay(snull) : Component(null), mData(null) {
}

BoundsOverlay::~BoundsOverlay() = default;

void BoundsOverlay::setSizing(Sizing value) {
   mData->dSizing = value;
   invalidatePaint();
}

void BoundsOverlay::setContentSize(Size value) {
   mData->dContent = value;
   invalidatePaint();
}

void BoundsOverlay::setShowing(sbool value) {
   mData->dShowing = value;
   invalidatePaint();
}

SafePointer<Component> BoundsOverlay::hitTest(Point) {
   return(SafePointer<Component>(null));
}

sbool BoundsOverlay::isNull() const {
   return(!mData);
}

Size BoundsOverlay::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(0.0_sd, 0.0_sd)));
}

void BoundsOverlay::onPaint(Canvas& canvas) {
   if (!mData->dShowing) {
      return;
   }
   const Rectangle area = bounds();
   const Rectangle box(0.0_sd, 0.0_sd, area.width(), area.height());
   const Rectangle picture = Placement::place(mData->dContent, box, mData->dSizing);
   const auto&     theme   = ThemeManager::theme();

   // The box the pane offers, then where the picture lands in it.
   canvas.strokeRectangle(box.inset(com::srishticpp::ui::geometry::Insets(0.5_sd)),
                          Pen(theme.color(ThemeColorToken::SEPARATOR), 1.0_sd));
   canvas.strokeRectangle(picture,
                          Pen(Paint(theme.color(ThemeColorToken::ACCENT)),
                              Stroke(1.5_sd, Stroke::LineCap::BUTT, Stroke::LineJoin::MITER, 10.0_sd,
                                     Array<sdouble>::of(6.0_sd, 4.0_sd), 0.0_sd)));
}
} // namespace com::example::svgplayground
