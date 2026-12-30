// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Box: measuring a child against a fixed inside, and placing it centred down the box in the reading direction.
#include "com/example/ui/windows/Box.hpp"

#include "com/srishticpp/lang/Double.hpp"
#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::windows {

Box::Box(SafePointer<Component> content, sdouble width, sdouble height, sbool fill)
   : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
   mData->dWidth   = width;
   mData->dHeight  = height;
   mData->dFill    = fill;
}

Size Box::onMeasure(Constraints constraints) {
   attach();
   const Size wanted = mData->dContent->measure(inside());

   return(constraints.constrain(Size(mData->dWidth, mData->dHeight > 0.0_sd ? mData->dHeight :
                                     wanted.height() + 2.0_sd * PADDING)));
}

void Box::onArrange(Rectangle localBounds) {
   attach();
   const Size      wanted = mData->dContent->measure(inside());
   const Rectangle room(PADDING, PADDING, Math::max(0.0_sd, localBounds.width() - 2.0_sd * PADDING),
                        Math::max(0.0_sd, localBounds.height() - 2.0_sd * PADDING));

   // Worked out left to right, centred down the box, and mirrored for a right-to-left reader.
   mData->dContent->arrange(inLayoutDirection(Rectangle(room.x(),
                                                        room.y() + (room.height() - wanted.height()) / 2.0_sd,
                                                        mData->dFill ? room.width() :
                                                        Math::min(room.width(), wanted.width()), wanted.height()),
                                              localBounds));
}

void Box::onPaint(Canvas& canvas) {
   const Rectangle    area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());
   const theme::Theme current = theme::ThemeManager::theme();

   canvas.fillRoundedRectangle(area, CornerRadius(6.0_sd),
                               Paint(current.color(theme::ThemeColorToken::RAISED_SURFACE)));
   canvas.strokeRoundedRectangle(area, CornerRadius(6.0_sd),
                                 Pen(current.color(theme::ThemeColorToken::TEXT_INPUT_BORDER), 1.0_sd));
   // A container's own onPaint is what paints its children.
   Container::onPaint(canvas);
}

Constraints Box::inside() const {
   return(Constraints(0.0_sd, Math::max(0.0_sd, mData->dWidth - 2.0_sd * PADDING), 0.0_sd,
                      mData->dHeight > 0.0_sd ? Math::max(0.0_sd, mData->dHeight - 2.0_sd * PADDING) :
                      Double::POSITIVE_INFINITY));
}

void Box::attach() {
   // Added at the first layout: a container takes children once a handle owns it.
   if (childCount() == 0_si) {
      addChild(mData->dContent);
   }
}
} // namespace com::example::ui::windows
