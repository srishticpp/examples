// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Stage: the playground's motions and shape outlines, worked out with Interpolators and PathBuilder.
#include "com/example/ui/animation/Stage.hpp"

#include "com/example/ui/animation/Subject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using com::srishticpp::ui::animation::Interpolators;
/// @endcond

Color Stage::accent() {
   return(Color::of(0.15_sd, 0.45_sd, 0.95_sd));
}

Color Stage::warm() {
   return(Color::of(0.95_sd, 0.45_sd, 0.20_sd));
}

Color Stage::themed(ThemeColorToken token) {
   return(ThemeManager::theme().color(token));
}

Color Stage::grid() {
   return(themed(ThemeColorToken::SEPARATOR));
}

Color Stage::colourAt(sint index) {
   const Array<Color> colours = Array<Color>::of(
      accent(), warm(), Color::of(0.13_sd, 0.65_sd, 0.42_sd), Color::of(0.55_sd, 0.35_sd, 0.90_sd),
      Color::of(0.90_sd, 0.25_sd, 0.30_sd), Color::of(0.10_sd, 0.65_sd, 0.70_sd));

   return(colours[index < 0_si || index >= colours.length() ? 0_si : index]);
}

Point Stage::bezierAt(Point p0, Point p1, Point p2, Point p3, sdouble t) {
   const Point a = Interpolators::lerp(p0, p1, t);
   const Point b = Interpolators::lerp(p1, p2, t);
   const Point c = Interpolators::lerp(p2, p3, t);
   const Point d = Interpolators::lerp(a, b, t);
   const Point e = Interpolators::lerp(b, c, t);

   return(Interpolators::lerp(d, e, t));
}

Point Stage::middle() {
   return(Point(PREVIEW_WIDTH / 2.0_sd, PREVIEW_HEIGHT / 2.0_sd));
}

Array<Point> Stage::bezierMotion() {
   return(Array<Point>::of(Point(90.0_sd, 170.0_sd), Point(250.0_sd, 0.0_sd), Point(480.0_sd, 240.0_sd),
                           Point(650.0_sd, 60.0_sd)));
}

Point Stage::motionCentre(const Subject& s) {
   const sdouble p = s.getAlong();
   const Point   c = middle();

   switch (s.getMotion()) {
   case 1:
      return(Point(c.x(), Interpolators::lerp(50.0_sd, 150.0_sd, p)));

   case 2:
      return(Interpolators::lerp(Point(150.0_sd, 50.0_sd), Point(560.0_sd, 150.0_sd), p));

   case 3: {
      const sdouble angle = -Math::PI / 2.0_sd + 2.0_sd * Math::PI * p;

      return(Point(c.x() + 70.0_sd * Math::cos(angle), c.y() + 70.0_sd * Math::sin(angle)));
   }

   case 4: {
      const Array<Point> k = bezierMotion();

      return(bezierAt(k[0_si], k[1_si], k[2_si], k[3_si], Math::max(0.0_sd, Math::min(1.0_sd, p))));
   }

   case 5:
   case 6:
      return(c);

   case 7: {
      const sdouble v = p > 1.0_sd ? 2.0_sd - p : p;   // off the floor and back

      return(Point(c.x(), Interpolators::lerp(40.0_sd, 170.0_sd, v)));
   }

   default: {
      const sdouble x = TRACK_LEFT + p * (TRACK_RIGHT - TRACK_LEFT) + BOX / 2.0_sd;

      return(Point(Math::max(BOX / 2.0_sd, Math::min(PREVIEW_WIDTH - BOX / 2.0_sd, x)), TRACK_Y + BOX / 2.0_sd));
   }
   }
}

Path Stage::shapePath(sint shape, sdouble size) {
   const sdouble h = size / 2.0_sd;

   switch (shape) {
   case 1:
   case RING:
      return(PathBuilder().addCircle(Point(0.0_sd, 0.0_sd), shape == RING ? h * 0.8_sd : h).build());

   case 2:
      return(PathBuilder().addPolygon(Array<Point>::of(Point(0.0_sd, -h), Point(h * 0.95_sd, h * 0.75_sd),
                                                       Point(-h * 0.95_sd, h * 0.75_sd))).build());

   case 3: {
      DynamicArray<Point> points(10_si);

      for (sint i = 0_si; i < 10_si; ++i) {
         const sdouble angle  = -Math::PI / 2.0_sd + static_cast<sdouble>(i) * Math::PI / 5.0_sd;
         const sdouble radius = i % 2_si == 0_si ? h : h * 0.45_sd;

         points.add(Point(radius * Math::cos(angle), radius * Math::sin(angle)));
      }
      return(PathBuilder().addPolygon(points.releaseAsArray()).build());
   }

   case 4:
      return(PathBuilder().addRoundedRectangle(Rectangle(-h * 1.5_sd, -h * 0.6_sd, size * 1.5_sd, size * 0.6_sd),
                                               CornerRadius(h * 0.6_sd)).build());

   case 5:
      return(PathBuilder().addPolygon(Array<Point>::of(Point(0.0_sd, -h), Point(h * 0.8_sd, 0.0_sd), Point(0.0_sd, h),
                                                       Point(-h * 0.8_sd, 0.0_sd))).build());

   case 7: {
      DynamicArray<Point> points(6_si);

      for (sint i = 0_si; i < 6_si; ++i) {
         const sdouble angle = static_cast<sdouble>(i) * Math::PI / 3.0_sd;

         points.add(Point(h * Math::cos(angle), h * Math::sin(angle)));
      }
      return(PathBuilder().addPolygon(points.releaseAsArray()).build());
   }

   default:
      return(PathBuilder().addRoundedRectangle(Rectangle(-h, -h, size, size), CornerRadius(size * 0.18_sd)).build());
   }
}
} // namespace com::example::ui::animation
