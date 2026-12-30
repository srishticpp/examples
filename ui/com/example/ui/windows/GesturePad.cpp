// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// GesturePad: applying a gesture's scale, rotation and translation to a drawn square.
#include "com/example/ui/windows/GesturePad.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::windows {

GesturePad::GesturePad() : mData(SafePointer<Data>::create()) {
}

void GesturePad::apply(const GestureEvent& gesture) {
   if (gesture.phase() == GesturePhase::BEGIN) {
      mData->dGestures++;
   }
   mData->dZoom   = Math::max(0.2_sd, Math::min(5.0_sd, mData->dZoom * gesture.scale()));
   mData->dAngle += gesture.rotation();
   mData->dOffset = Point(mData->dOffset.x() + gesture.translation().x(),
                          mData->dOffset.y() + gesture.translation().y());
   mData->dLast = String::format("gesture {} {} on {} at ({:.0f}, {:.0f}), screen ({:.0f}, {:.0f}): "
                                 "zoom {:.2f}, turn {:.1f} deg"_s,
                                 mData->dGestures, phaseName(gesture.phase()), deviceName(gesture.device()),
                                 gesture.position().x(), gesture.position().y(),
                                 gesture.screenPosition().x(), gesture.screenPosition().y(),
                                 mData->dZoom, mData->dAngle);
   invalidatePaint();
}

void GesturePad::reset() {
   mData->dZoom   = 1.0_sd;
   mData->dAngle  = 0.0_sd;
   mData->dOffset = Point();
   mData->dLast   = "Pinch, turn or drag two fingers here"_s;
   invalidatePaint();
}

Size GesturePad::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(640.0_sd, 300.0_sd)));
}

void GesturePad::onPaint(Canvas& canvas) {
   const Rectangle    area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());
   const theme::Theme current = theme::ThemeManager::theme();

   canvas.fillRoundedRectangle(area, CornerRadius(10.0_sd),
                               Paint(current.color(theme::ThemeColorToken::RAISED_SURFACE)));
   canvas.save();
   try {
      canvas.translate(area.width() / 2.0_sd + mData->dOffset.x(), area.height() / 2.0_sd + mData->dOffset.y());
      canvas.transform(Transform::rotation(mData->dAngle * Math::PI / 180.0_sd));
      canvas.transform(Transform::scaling(mData->dZoom, mData->dZoom));
      canvas.fillRoundedRectangle(Rectangle(-50.0_sd, -50.0_sd, 100.0_sd, 100.0_sd), CornerRadius(12.0_sd),
                                  Paint(Color::of(0.15_sd, 0.45_sd, 0.95_sd)));
      canvas.drawLine(Point(0.0_sd, 0.0_sd), Point(0.0_sd, -50.0_sd), Pen(Color::white(), 4.0_sd));
      canvas.restore();
   } catch (...) {
      canvas.restore();
      throw;
   }
   TextLayout text = TextLayout::shape(mData->dLast, Font(Typeface(FontManager::defaultFamily()), 13.0_sd));

   canvas.drawText(text, Point(12.0_sd, area.height() - 14.0_sd),
                   Paint(current.color(theme::ThemeColorToken::TEXT)));
}

String GesturePad::phaseName(GesturePhase phase) {
   switch (phase) {
   case GesturePhase::BEGIN: return("begin"_s);

   case GesturePhase::UPDATE: return("update"_s);

   case GesturePhase::END: return("end"_s);

   case GesturePhase::CANCEL: return("cancel"_s);
   }
   return("?"_s);
}

String GesturePad::deviceName(PointerDeviceType device) {
   return(device == PointerDeviceType::TOUCH ? "touch"_s :
          device == PointerDeviceType::TRACKPAD ? "trackpad"_s : "other"_s);
}
} // namespace com::example::ui::windows
