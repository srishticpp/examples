// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the scene item ScenePlayground uses to show an item taking the pointer itself; implementation.
#include "com/example/ui/graphics/TurnHandle.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::graphics {

TurnHandle::TurnHandle() : GraphicsItem(), mData(SafePointer<Data>::create()) {
   setCursor(Cursor::POINTER);
   setTooltip("Drag to turn the table"_s);
}

Rectangle TurnHandle::boundingRect() const {
   return(Rectangle(-7.0_sd, -7.0_sd, 14.0_sd, 14.0_sd));
}

sbool TurnHandle::contains(Point point) const {
   return(point.x() * point.x() + point.y() * point.y() <= 49.0_sd);
}

void TurnHandle::paint(Canvas& canvas) {
   const Path circle = PathBuilder().addCircle(Point(0.0_sd, 0.0_sd), 6.0_sd).build();

   canvas.fillPath(circle, Paint(Color::of(0.95_sd, 0.6_sd, 0.1_sd)));
   canvas.strokePath(circle, Pen(Color::of(0.4_sd, 0.25_sd, 0.0_sd), 1.0_sd));
}

sbool TurnHandle::onPointer(EventType type, Point point, const PointerEvent&) {
   SafePointer<GraphicsItem> table = parent();

   if (!table) {
      return(false);
   }
   // The pointer's angle about the table's pivot, in the scene: the table turns by however far it swept.
   const Point   pivot = table->mapToScene(table->transformOrigin());
   const Point   at    = mapToScene(point);
   const sdouble angle = Math::atan2(at.y() - pivot.y(), at.x() - pivot.x()) * 180.0_sd / Math::PI;

   if (type == EventType::POINTER_DOWN) {
      mData->dStartAngle    = angle;
      mData->dStartRotation = table->rotation();
      return(true);
   }
   if (type == EventType::POINTER_MOVE) {
      table->setRotation(mData->dStartRotation + angle - mData->dStartAngle);
      return(true);
   }
   return(type == EventType::POINTER_UP);
}
} // namespace com::example::ui::graphics
