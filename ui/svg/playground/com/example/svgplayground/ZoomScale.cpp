// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/ZoomScale.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/graphics/Paint.hpp"
#include "com/srishticpp/ui/graphics/TextLayout.hpp"
#include "com/srishticpp/ui/theme/ThemeManager.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::graphics::Font;
using com::srishticpp::ui::graphics::Paint;
using com::srishticpp::ui::graphics::TextLayout;
using com::srishticpp::ui::theme::ThemeColorToken;
using com::srishticpp::ui::theme::ThemeManager;
using com::srishticpp::ui::theme::ThemeMetricToken;

const sdouble ZoomScale::LEAST = -2.0_sd;
const sdouble ZoomScale::MOST  = 3.0_sd;

namespace {
/// The marks are small print: three quarters of the body size.
Font markFont() {
   const Font body = ThemeManager::theme().font();

   return(body.withSize(body.size() * 0.75_sd));
}
} // namespace

sdouble ZoomScale::positionOf(sdouble zoom) {
   const sdouble position = Math::log(Math::max(zoom, 0.0001_sd)) / Math::log(2.0_sd);

   return(Math::max(LEAST, Math::min(MOST, position)));
}

sdouble ZoomScale::zoomAt(sdouble position) {
   return(Math::pow(2.0_sd, position));
}

Array<sdouble> ZoomScale::marks() {
   return(Array<sdouble>::of(0.25_sd, 1.0_sd, 2.0_sd, 4.0_sd, 8.0_sd));
}

ZoomScale::ZoomScale(snull) : Component(null) {
}

ZoomScale::~ZoomScale() = default;

Size ZoomScale::onMeasure(Constraints constraints) {
   const TextLayout probe = TextLayout::shape("800%"_s, markFont());

   return(constraints.constrain(Size(0.0_sd, Math::ceil(probe.metrics().lineHeight()))));
}

void ZoomScale::onPaint(Canvas& canvas) {
   const auto&     theme = ThemeManager::theme();
   const Rectangle area  = bounds();
   const Font      font  = markFont();
   const Paint     ink   = Paint(theme.color(ThemeColorToken::SECONDARY_TEXT));
   // Where the slider centres its thumb: half a thumb in from either end.
   const sdouble        radius = theme.metric(ThemeMetricToken::THUMB_SIZE) / 2.0_sd;
   const sdouble        travel = Math::max(0.0_sd, area.width() - 2.0_sd * radius);
   const Array<sdouble> zooms  = marks();

   for (sint i = 0_si; i < zooms.length(); ++i) {
      const TextLayout label = TextLayout::shape(String::format("{}%"_s,
                                                                static_cast<sint>(zooms[i] * 100.0_sd)), font);
      const sdouble width    = label.metrics().advance();
      const sdouble fraction = (positionOf(zooms[i]) - LEAST) / (MOST - LEAST);
      const sdouble centre   = radius + travel * fraction;
      // Centred under the thumb's place, kept whole inside the scale.
      const sdouble left = Math::max(0.0_sd, Math::min(area.width() - width, centre - width / 2.0_sd));

      canvas.drawText(label, Point(left, label.metrics().ascent()), ink);
   }
}
} // namespace com::example::svgplayground
