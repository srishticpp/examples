// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Preview: painting the subject where its motion and progress put it, turned, scaled and tinted.
#include "com/example/ui/animation/Preview.hpp"

#include "com/example/ui/animation/Stage.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using com::srishticpp::ui::theme::ThemeColorToken;
/// @endcond

Preview::Preview() : Component(), mData(SafePointer<Data>::create()) {
}

Preview::Preview(snull) : Component(null), mData(null) {
}

Subject Preview::subject() const {
   return(mData->dSubject);
}

void Preview::setSubject(Subject value) {
   mData->dSubject = value;
   invalidatePaint();
}

void Preview::setCrowd(DynamicArray<Point> positions) {
   mData->dCrowd = positions;
   invalidatePaint();
}

void Preview::setPath(Path value) {
   mData->dPath = value;
   invalidatePaint();
}

Size Preview::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(Stage::PREVIEW_WIDTH, Stage::PREVIEW_HEIGHT)));
}

void Preview::onPaint(Canvas& canvas) {
   canvas.fillRoundedRectangle(Rectangle(0.0_sd, 0.0_sd, Stage::PREVIEW_WIDTH, Stage::PREVIEW_HEIGHT),
                               CornerRadius(10.0_sd), Paint(Stage::themed(ThemeColorToken::RAISED_SURFACE)));
   for (sint i = 0_si; i <= 8_si; ++i) {
      const sdouble x = Stage::TRACK_LEFT +
                        (Stage::TRACK_RIGHT - Stage::TRACK_LEFT) * static_cast<sdouble>(i) / 8.0_sd +
                        Stage::BOX / 2.0_sd;

      canvas.drawLine(Point(x, 20.0_sd), Point(x, Stage::PREVIEW_HEIGHT - 20.0_sd), Pen(Stage::grid(), 1.0_sd));
   }
   paintGuide(canvas);
   if (!mData->dPath.isNull()) {
      canvas.strokePath(mData->dPath, Pen(Paint(Stage::grid()), Stroke(2.0_sd, Stroke::LineCap::ROUND,
                                                                       Stroke::LineJoin::ROUND)));
   }
   for (sint i = 0_si; i < mData->dCrowd.size(); ++i) {
      canvas.fillPath(PathBuilder().addCircle(mData->dCrowd[i], 4.0_sd).build(),
                      Paint(Brush::solid(i % 2_si == 0_si ? Stage::accent() : Stage::warm()), 0.8_sd));
   }
   const Subject& s      = mData->dSubject;
   const Point    centre = s.getAt().isNull() ? Stage::motionCentre(s) : s.getAt();
   // The turn and the pulse are motions of their own: the progress is an angle or a size.
   const sbool   onTrack = s.getAt().isNull();
   const sdouble angle   = s.getAngle() + (onTrack && s.getMotion() == 5_si ? 360.0_sd * s.getAlong() : 0.0_sd);
   const sdouble scale   = s.getScale() * (onTrack && s.getMotion() == 6_si ? 0.4_sd + 1.2_sd * s.getAlong() : 1.0_sd);
   const Paint   tint(Brush::solid(s.getTint()), Math::max(0.0_sd, Math::min(1.0_sd, s.getOpacity())));

   canvas.save();
   try {
      canvas.translate(centre.x(), centre.y());
      canvas.transform(Transform::rotation(angle * Math::PI / 180.0_sd));
      canvas.transform(Transform::scaling(scale, scale));
      if (s.getShape() == Stage::RING) {
         canvas.strokePath(Stage::shapePath(s.getShape(), s.getSize()),
                           Pen(tint, Stroke(s.getSize() * 0.22_sd, Stroke::LineCap::ROUND, Stroke::LineJoin::ROUND)));
      } else {
         canvas.fillPath(Stage::shapePath(s.getShape(), s.getSize()), tint);
      }
      canvas.restore();
   } catch (...) {
      canvas.restore();
      throw;
   }
}

void Preview::paintGuide(Canvas& canvas) {
   const Subject& s = mData->dSubject;
   const Pen      dashed(Paint(Stage::grid()), Stroke(1.5_sd, Stroke::LineCap::BUTT, Stroke::LineJoin::MITER, 10.0_sd,
                                                      Array<sdouble>::of(6.0_sd, 5.0_sd)));
   const Point c = Stage::middle();

   if (!s.getAt().isNull() || !mData->dCrowd.isEmpty()) {
      return;   // a path of its own, or the crowd: no guide of the motion's
   }
   switch (s.getMotion()) {
   case 1:
      canvas.drawLine(Point(c.x(), 50.0_sd), Point(c.x(), 150.0_sd), dashed);
      break;

   case 2:
      canvas.drawLine(Point(150.0_sd, 50.0_sd), Point(560.0_sd, 150.0_sd), dashed);
      break;

   case 3:
      canvas.strokePath(PathBuilder().addCircle(c, 70.0_sd).build(), dashed);
      break;

   case 4: {
      const Array<Point> k = Stage::bezierMotion();

      canvas.strokePath(PathBuilder().moveTo(k[0_si]).cubicTo(k[1_si], k[2_si], k[3_si]).build(), dashed);
      break;
   }

   case 5:
   case 6:
      canvas.drawLine(Point(c.x() - 8.0_sd, c.y()), Point(c.x() + 8.0_sd, c.y()), dashed);
      canvas.drawLine(Point(c.x(), c.y() - 8.0_sd), Point(c.x(), c.y() + 8.0_sd), dashed);
      break;

   case 7:
   {
      const sdouble floor = 170.0_sd + Stage::BOX / 2.0_sd;

      canvas.drawLine(Point(c.x() - 80.0_sd, floor), Point(c.x() + 80.0_sd, floor), dashed);
   }
   break;

   default:
      canvas.drawLine(Point(Stage::TRACK_LEFT, Stage::TRACK_Y + Stage::BOX),
                      Point(Stage::TRACK_RIGHT + Stage::BOX, Stage::TRACK_Y + Stage::BOX), dashed);
      break;
   }
}
} // namespace com::example::ui::animation
