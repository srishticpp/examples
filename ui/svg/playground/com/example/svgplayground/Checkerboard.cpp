// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/Checkerboard.hpp"

#include "com/example/svgplayground/Placement.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/graphics/Color.hpp"
#include "com/srishticpp/ui/graphics/Paint.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::graphics::Color;
using com::srishticpp::ui::graphics::Paint;

namespace {
/// The side of one square, in logical pixels: the same at every zoom.
const sdouble SQUARE = 8.0_sd;
} // namespace

Checkerboard::Checkerboard(Size content, Sizing sizing) : mData(SafePointer<Data>::create()) {
   mData->dContent = content;
   mData->dSizing  = sizing;
}

Checkerboard::Checkerboard(snull) : Component(null), mData(null) {
}

Checkerboard::~Checkerboard() = default;

void Checkerboard::setSizing(Sizing value) {
   mData->dSizing = value;
   invalidatePaint();
}

void Checkerboard::setContentSize(Size value) {
   mData->dContent = value;
   invalidatePaint();
}

sbool Checkerboard::isNull() const {
   return(!mData);
}

Size Checkerboard::onMeasure(Constraints constraints) {
   // As small as it may be: the ground takes the size of what it lies under.
   return(constraints.constrain(Size(0.0_sd, 0.0_sd)));
}

void Checkerboard::onPaint(Canvas& canvas) {
   const Rectangle area = bounds();
   const Rectangle box(0.0_sd, 0.0_sd, area.width(), area.height());
   const Rectangle picture = Placement::place(mData->dContent, box, mData->dSizing);
   // Where the picture and the pane meet: a filled picture runs past the pane.
   // Pulled a pixel in on every side: each view rounds where it draws in its
   // own way, and a ground reaching past the picture showed as a stripe of
   // squares along one edge.
   const sdouble left   = Math::ceil(Math::max(box.x(), picture.x())) + 1.0_sd;
   const sdouble top    = Math::ceil(Math::max(box.y(), picture.y())) + 1.0_sd;
   const sdouble right  = Math::floor(Math::min(box.right(), picture.right())) - 1.0_sd;
   const sdouble bottom = Math::floor(Math::min(box.y() + box.height(), picture.y() + picture.height())) - 1.0_sd;

   if (right <= left || bottom <= top) {
      return;
   }
   const Paint light = Paint(Color::of(1.0_sd, 1.0_sd, 1.0_sd));
   const Paint dark  = Paint(Color::of(0.88_sd, 0.88_sd, 0.90_sd));

   canvas.fillRectangle(Rectangle(left, top, right - left, bottom - top), light);
   // Counted from the picture's own corner, so the pattern lies on the
   // document the same way in both panes, cut or not.
   const sint firstRow    = static_cast<sint>(Math::floor((top - picture.y()) / SQUARE));
   const sint firstColumn = static_cast<sint>(Math::floor((left - picture.x()) / SQUARE));

   for (sint row = firstRow; picture.y() + row * SQUARE < bottom; ++row) {
      for (sint column = firstColumn; picture.x() + column * SQUARE < right; ++column) {
         if ((row + column) % 2_si == 0_si) {
            continue;
         }
         const sdouble x = Math::max(left, picture.x() + column * SQUARE);
         const sdouble y = Math::max(top, picture.y() + row * SQUARE);
         const sdouble w = Math::min(right, picture.x() + (column + 1_si) * SQUARE) - x;
         const sdouble h = Math::min(bottom, picture.y() + (row + 1_si) * SQUARE) - y;

         canvas.fillRectangle(Rectangle(x, y, w, h), dark);
      }
   }
}
} // namespace com::example::svgplayground
