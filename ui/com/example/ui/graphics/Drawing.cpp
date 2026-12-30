// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the component that draws every canvas operation, panel by panel: implementation.
#include "com/example/ui/graphics/Drawing.hpp"

namespace com::example::ui::graphics {

Drawing::Drawing(snull) : Component(null) {
}

Size Drawing::onMeasure(Constraints constraints) {
   return(constraints.constrain(Size(900.0_sd, 700.0_sd)));
}

void Drawing::onPaint(Canvas& canvas) {
   shapes(canvas, Point(20.0_sd, 20.0_sd));
   strokes(canvas, Point(320.0_sd, 20.0_sd));
   paths(canvas, Point(620.0_sd, 20.0_sd));
   builders(canvas, Point(20.0_sd, 200.0_sd));
   dashes(canvas, Point(320.0_sd, 200.0_sd));
   gradients(canvas, Point(620.0_sd, 200.0_sd));
   clipping(canvas, Point(20.0_sd, 410.0_sd));
   transforms(canvas, Point(320.0_sd, 410.0_sd));
   pathClipping(canvas, Point(620.0_sd, 410.0_sd));
   writing(canvas, Point(20.0_sd, 580.0_sd));
}

void Drawing::shapes(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Rectangles"_s);
   canvas.fillRectangle(Rectangle(at.x(), at.y() + 24.0_sd, 120.0_sd, 60.0_sd),
                        Paint(accent()));
   canvas.fillRoundedRectangle(Rectangle(at.x() + 132.0_sd, at.y() + 24.0_sd, 120.0_sd,
                                         60.0_sd),
                               CornerRadius(14.0_sd), Paint(warm()));
   // The same fill at a third of its opacity, over the two above it.
   canvas.fillRoundedRectangle(Rectangle(at.x() + 40.0_sd, at.y() + 54.0_sd, 160.0_sd,
                                         50.0_sd),
                               CornerRadius(10.0_sd),
                               Paint(Brush::solid(ink()), 0.33_sd));
   canvas.strokeRectangle(Rectangle(at.x(), at.y() + 116.0_sd, 252.0_sd, 40.0_sd),
                          Pen(ink(), 1.0_sd));
}

void Drawing::strokes(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Strokes"_s);

   const Stroke::LineCap  caps[] = { Stroke::LineCap::BUTT, Stroke::LineCap::ROUND,
                                     Stroke::LineCap::SQUARE };
   const Stroke::LineJoin joins[] = { Stroke::LineJoin::MITER, Stroke::LineJoin::ROUND,
                                      Stroke::LineJoin::BEVEL };

   for (sint i = 0_si; i < 3_si; ++i) {
      const sdouble y = at.y() + 34.0_sd + static_cast<sdouble>(i) * 22.0_sd;

      canvas.drawLine(Point(at.x() + 8.0_sd, y), Point(at.x() + 110.0_sd, y),
                      Pen(Paint(accent()), Stroke(9.0_sd, caps[i], Stroke::LineJoin::ROUND)));
   }
   for (sint i = 0_si; i < 3_si; ++i) {
      const sdouble x = at.x() + 140.0_sd + static_cast<sdouble>(i) * 40.0_sd;
      // A corner is where a join shows: two segments meeting at a point.
      const Path corner = PathBuilder()
                          .moveTo(Point(x, at.y() + 110.0_sd))
                          .lineTo(Point(x + 16.0_sd, at.y() + 60.0_sd))
                          .lineTo(Point(x + 32.0_sd, at.y() + 110.0_sd))
                          .build();

      canvas.strokePath(corner, Pen(Paint(warm()),
                                    Stroke(9.0_sd, Stroke::LineCap::BUTT, joins[i])));
   }
   canvas.strokeRectangle(Rectangle(at.x(), at.y() + 116.0_sd, 252.0_sd, 40.0_sd),
                          Pen(ink(), 1.0_sd));
}

void Drawing::paths(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Paths"_s);
   canvas.fillPath(star(Point(at.x() + 60.0_sd, at.y() + 78.0_sd), 44.0_sd, 18.0_sd),
                   Paint(accent()));
   canvas.strokePath(star(Point(at.x() + 170.0_sd, at.y() + 78.0_sd), 44.0_sd, 18.0_sd),
                     Pen(Paint(warm()), Stroke(3.0_sd, Stroke::LineCap::ROUND, Stroke::LineJoin::ROUND)));
   // Curves: one quadratic, one cubic, side by side.
   canvas.strokePath(PathBuilder()
                     .moveTo(Point(at.x() + 8.0_sd, at.y() + 150.0_sd))
                     .quadraticTo(Point(at.x() + 60.0_sd, at.y() + 108.0_sd),
                                  Point(at.x() + 120.0_sd, at.y() + 150.0_sd))
                     .cubicTo(Point(at.x() + 160.0_sd, at.y() + 190.0_sd),
                              Point(at.x() + 200.0_sd, at.y() + 112.0_sd),
                              Point(at.x() + 244.0_sd, at.y() + 150.0_sd))
                     .build(),
                     Pen(ink(), 2.0_sd));
}

void Drawing::builders(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Path shapes"_s);
   // An ellipse, a wedge, a ring segment and a polygon -- each one call.
   canvas.fillPath(PathBuilder()
                   .addEllipse(Rectangle(at.x(), at.y() + 28.0_sd, 76.0_sd, 48.0_sd))
                   .build(), Paint(accent()));
   canvas.fillPath(PathBuilder()
                   .addPie(Rectangle(at.x() + 84.0_sd, at.y() + 24.0_sd, 56.0_sd,
                                     56.0_sd),
                           -Math::PI / 2.0_sd, Math::PI * 1.35_sd)
                   .build(), Paint(warm()));
   canvas.fillPath(PathBuilder()
                   .addRingSegment(Point(at.x() + 176.0_sd, at.y() + 52.0_sd), 28.0_sd,
                                   16.0_sd, -Math::PI / 2.0_sd, Math::PI * 1.5_sd)
                   .build(), Paint(Color::of(0.45_sd, 0.35_sd, 0.85_sd)));
   canvas.fillPath(PathBuilder()
                   .addPolygon(Array<Point>::of(
                                  Point(at.x() + 224.0_sd, at.y() + 78.0_sd),
                                  Point(at.x() + 238.0_sd, at.y() + 28.0_sd),
                                  Point(at.x() + 252.0_sd, at.y() + 78.0_sd)))
                   .build(), Paint(ink()));
   // A rounded rectangle asked to be rounder than it is wide is a stadium,
   // not a shape that folds through itself.
   canvas.strokePath(PathBuilder()
                     .addRoundedRectangle(Rectangle(at.x(), at.y() + 96.0_sd, 252.0_sd,
                                                    36.0_sd),
                                          CornerRadius(200.0_sd))
                     .build(), Pen(ink(), 1.5_sd));
   // An arc is an open piece of an ellipse; arcTo joins one to what came
   // before, which is how an outline of curves stays one contour.
   canvas.strokePath(PathBuilder()
                     .moveTo(Point(at.x(), at.y() + 156.0_sd))
                     .arcTo(Rectangle(at.x() + 20.0_sd, at.y() + 132.0_sd, 100.0_sd,
                                      48.0_sd), Math::PI, -Math::PI)
                     .lineTo(Point(at.x() + 252.0_sd, at.y() + 156.0_sd))
                     .build(),
                     Pen(Paint(accent()), Stroke(2.5_sd, Stroke::LineCap::ROUND,
                                                 Stroke::LineJoin::ROUND)));
}

void Drawing::dashes(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Dashes"_s);

   const Array<sdouble> patterns[] = {
      Array<sdouble>::of(6.0_sd,  4.0_sd),
      Array<sdouble>::of(1.0_sd,  5.0_sd),
      Array<sdouble>::of(12.0_sd,  4.0_sd,2.0_sd, 4.0_sd)
   };

   for (sint i = 0_si; i < 3_si; ++i) {
      const sdouble y = at.y() + 34.0_sd + static_cast<sdouble>(i) * 18.0_sd;

      canvas.drawLine(Point(at.x(), y), Point(at.x() + 252.0_sd, y),
                      Pen(Paint(ink()),
                          Stroke(2.0_sd, Stroke::LineCap::BUTT, Stroke::LineJoin::MITER,
                                 10.0_sd, patterns[i])));
   }
   // The same pattern, moved along by its offset: three lines that differ
   // only in where the pattern starts.
   for (sint i = 0_si; i < 3_si; ++i) {
      const sdouble y = at.y() + 96.0_sd + static_cast<sdouble>(i) * 14.0_sd;

      canvas.drawLine(Point(at.x(), y), Point(at.x() + 252.0_sd, y),
                      Pen(Paint(accent()),
                          Stroke(3.0_sd, Stroke::LineCap::ROUND, Stroke::LineJoin::ROUND,
                                 10.0_sd, Array<sdouble>::of(2.0_sd, 10.0_sd),
                                 static_cast<sdouble>(i) * 4.0_sd)));
   }
   // A curve dashes the same way, because the pattern is walked along the
   // outline rather than applied to straight lines only.
   canvas.strokePath(PathBuilder()
                     .addCircle(Point(at.x() + 126.0_sd, at.y() + 164.0_sd), 26.0_sd)
                     .build(),
                     Pen(Paint(warm()),
                         Stroke(3.0_sd, Stroke::LineCap::BUTT, Stroke::LineJoin::ROUND,
                                10.0_sd, Array<sdouble>::of(7.0_sd, 5.0_sd))));
}

void Drawing::gradients(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Gradients"_s);

   const Array<GradientStop> sweep = Array<GradientStop>::of(
      GradientStop(0.0_sd, accent()),
      GradientStop(0.5_sd, Color::of(0.55_sd, 0.35_sd, 0.85_sd)),
      GradientStop(1.0_sd, warm()));

   canvas.fillRectangle(Rectangle(at.x(), at.y() + 24.0_sd, 252.0_sd, 56.0_sd),
                        Paint(Brush::gradient(
                                 Gradient::linear(Point(at.x(), at.y() + 24.0_sd),
                                                  Point(at.x() + 252.0_sd,
                                                        at.y() + 80.0_sd), sweep)),
                              1.0_sd));
   canvas.fillRoundedRectangle(Rectangle(at.x(), at.y() + 90.0_sd, 252.0_sd, 66.0_sd),
                               CornerRadius(12.0_sd),
                               Paint(Brush::gradient(
                                        Gradient::radial(Point(at.x() + 126.0_sd,
                                                               at.y() + 123.0_sd),
                                                         120.0_sd, sweep)), 1.0_sd));
}

void Drawing::clipping(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Clip and restore"_s);
   canvas.save();
   try {
      // Everything after this is cut to the box, however far it reaches.
      canvas.clip(Rectangle(at.x(), at.y() + 24.0_sd, 120.0_sd, 132.0_sd));
      for (sint i = 0_si; i < 9_si; ++i) {
         const sdouble y = at.y() + 24.0_sd + static_cast<sdouble>(i) * 16.0_sd;

         canvas.fillRectangle(Rectangle(at.x() - 20.0_sd, y, 300.0_sd, 8.0_sd),
                              Paint(i % 2_si == 0_si ? accent() : warm()));
      }
      canvas.restore();
   } catch (...) {
      canvas.restore();
      throw;
   }
   // Outside the clip that has been given back: the same rows, uncut.
   for (sint i = 0_si; i < 9_si; ++i) {
      const sdouble y = at.y() + 24.0_sd + static_cast<sdouble>(i) * 16.0_sd;

      canvas.fillRectangle(Rectangle(at.x() + 132.0_sd, y, 120.0_sd, 8.0_sd),
                           Paint(Brush::solid(i % 2_si == 0_si ? accent() : warm()),
                                 0.35_sd));
   }
}

void Drawing::pathClipping(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Clip to a path"_s);

   // A star, filled by drawing straight over the whole panel.
   canvas.save();
   try {
      canvas.clip(star(Point(at.x() + 40.0_sd, at.y() + 84.0_sd), 40.0_sd, 17.0_sd));
      stripes(canvas, Rectangle(at.x() - 10.0_sd, at.y() + 24.0_sd, 120.0_sd, 130.0_sd));
      canvas.restore();
   } catch (...) {
      canvas.restore();
      throw;
   }
   // Two discs, one clip inside the other: what is left is the lens they
   // share, because a clip can only ever narrow.
   canvas.save();
   try {
      canvas.clip(PathBuilder().addCircle(Point(at.x() + 118.0_sd, at.y() + 84.0_sd),
                                          32.0_sd).build());
      canvas.clip(PathBuilder().addCircle(Point(at.x() + 148.0_sd, at.y() + 84.0_sd),
                                          32.0_sd).build());
      stripes(canvas, Rectangle(at.x() + 80.0_sd, at.y() + 24.0_sd, 120.0_sd, 130.0_sd));
      canvas.restore();
   } catch (...) {
      canvas.restore();
      throw;
   }
   // One path of two circles, read by the even-odd rule: the inner one is a
   // hole rather than more of the same, and no contour had to be reversed.
   canvas.save();
   try {
      canvas.clip(PathBuilder().addCircle(Point(at.x() + 212.0_sd, at.y() + 84.0_sd),
                                          40.0_sd)
                  .addCircle(Point(at.x() + 212.0_sd, at.y() + 84.0_sd), 20.0_sd).build(),
                  FillRule::EVEN_ODD);
      stripes(canvas, Rectangle(at.x() + 168.0_sd, at.y() + 24.0_sd, 92.0_sd, 130.0_sd));
      canvas.restore();
   } catch (...) {
      canvas.restore();
      throw;
   }
}

void Drawing::stripes(Canvas& canvas, Rectangle box) {
   for (sint i = 0_si; i * 10_si < static_cast<sint>(box.height()); ++i) {
      canvas.fillRectangle(Rectangle(box.x(), box.y() + static_cast<sdouble>(i) * 10.0_sd,
                                     box.width(), 6.0_sd),
                           Paint(i % 2_si == 0_si ? accent() : warm()));
   }
}

void Drawing::transforms(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Transforms"_s);
   for (sint i = 0_si; i < 5_si; ++i) {
      canvas.save();
      try {
         const sdouble turn = Math::PI / 9.0_sd * static_cast<sdouble>(i);
         const sdouble size = 1.0_sd - static_cast<sdouble>(i) * 0.12_sd;

         canvas.translate(at.x() + 60.0_sd + static_cast<sdouble>(i) * 44.0_sd,
                          at.y() + 90.0_sd);
         canvas.transform(Transform::rotation(turn));
         canvas.transform(Transform::scaling(size, size));
         canvas.fillRoundedRectangle(Rectangle(-26.0_sd, -26.0_sd, 52.0_sd, 52.0_sd),
                                     CornerRadius(8.0_sd),
                                     Paint(Brush::solid(accent()),
                                           1.0_sd - static_cast<sdouble>(i) * 0.15_sd));
         canvas.restore();
      } catch (...) {
         canvas.restore();
         throw;
      }
   }
}

void Drawing::writing(Canvas& canvas, Point at) {
   caption(canvas, Point(at.x(), at.y() + 12.0_sd), "Text"_s);

   const theme::Theme current = theme::ThemeManager::theme();
   const TextLayout   line    = TextLayout::shape(
      "A canvas draws a shaped layout, not a string: "
      "తెలుగు, العربية, 中文 and \U0001F30D all come through the same call."_s,
      current.font());

   canvas.drawText(line, Point(at.x(), at.y() + 44.0_sd), Paint(ink()));
   // The same layout under a gradient, to show text takes any paint.
   canvas.drawText(line, Point(at.x(), at.y() + 72.0_sd),
                   Paint(Brush::gradient(
                            Gradient::linear(Point(at.x(), 0.0_sd),
                                             Point(at.x() + line.metrics().advance(),
                                                   0.0_sd),
                                             Array<GradientStop>::of(
                                                GradientStop(0.0_sd, accent()),
                                                GradientStop(1.0_sd, warm())))), 1.0_sd));
}

Color Drawing::ink() {
   return(Color::of(0.13_sd, 0.16_sd, 0.22_sd));
}

Color Drawing::accent() {
   return(Color::of(0.15_sd, 0.45_sd, 0.95_sd));
}

Color Drawing::warm() {
   return(Color::of(0.95_sd, 0.45_sd, 0.20_sd));
}

Path Drawing::star(Point centre, sdouble outer, sdouble inner) {
   PathBuilder builder;

   for (sint i = 0_si; i < 10_si; ++i) {
      const sdouble radius = (i % 2_si) == 0_si ? outer : inner;
      const sdouble angle  = -Math::PI / 2.0_sd +
                             Math::PI * static_cast<sdouble>(i) / 5.0_sd;
      const Point at(centre.x() + radius * Math::cos(angle),
                     centre.y() + radius * Math::sin(angle));

      if (i == 0_si) {
         (void)builder.moveTo(at);
      } else {
         (void)builder.lineTo(at);
      }
   }
   return(builder.close().build());
}

void Drawing::caption(Canvas& canvas, Point at, const String& text) {
   const TextLayout layout = TextLayout::shape(text, theme::ThemeManager::theme().font());

   canvas.drawText(layout, at, Paint(ink()));
}
} // namespace com::example::ui::graphics
