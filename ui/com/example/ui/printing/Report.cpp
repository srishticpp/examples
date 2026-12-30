// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: how the report lays its lines out on whatever page it is given.
#include "com/example/ui/printing/Report.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::printing {

const sint    Report::LINES       = 120_si;
const sdouble Report::LINE_HEIGHT = 18.0_sd;

sint Report::pageCount(const PageSetup& page) {
   return((LINES + linesPerPage(page) - 1_si) / linesPerPage(page));
}

void Report::paintPage(Canvas& canvas, sint index, const PageSetup& page) {
   const Font heading(Typeface::sansSerif(), 16.0_sd);
   const Font body(Typeface::serif(), 11.0_sd);
   const sint perPage = linesPerPage(page);

   // The canvas's origin is the top left of the box the margins leave; a rule under the heading spans it.
   canvas.drawText(TextLayout::shape(String::format("Quarterly report, page {} of {}"_s, index + 1_si,
                                                    pageCount(page)), heading),
                   Point(0.0_sd, 16.0_sd), Paint(Color::black()));
   canvas.drawLine(Point(0.0_sd, 24.0_sd), Point(page.textWidth(), 24.0_sd), Pen(Color::black(), 0.5_sd));
   for (sint line = 0_si; line < perPage && index * perPage + line < LINES; ++line) {
      const sint    number = index * perPage + line + 1_si;
      const sdouble y      = 48.0_sd + static_cast<sdouble>(line) * LINE_HEIGHT;

      canvas.drawText(TextLayout::shape(String::format("{}.  Line {} of the report, set in points."_s, number,
                                                       number), body),
                      Point(0.0_sd, y), Paint(Color::black()));
   }
   // A footer in the bottom margin: drawing is clipped to the paper, not to the margins' box.
   canvas.drawText(TextLayout::shape("Srishti UI printing"_s, body),
                   Point(0.0_sd, page.textHeight() + 36.0_sd), Paint(Color::of(0.4_sd, 0.4_sd, 0.4_sd)));
}

sint Report::linesPerPage(const PageSetup& page) {
   return(Math::max(1_si, static_cast<sint>((page.textHeight() - 48.0_sd) / LINE_HEIGHT)));
}
} // namespace com::example::ui::printing
