/*
 * The PDF Playground sample guide's pages, painted for PdfPrinter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/pdfplayground/GuidePages.hpp"

#include "com/example/pdfplayground/SampleDocument.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::pdfplayground {
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::print;

namespace {
/// The space a line of the body takes, in points.
const sdouble LINE_HEIGHT = 17.0_sd;
/// Where the first page's figure starts, below the paragraphs, in the canvas's points.
const sdouble FIGURE_TOP    = 330.0_sd;
const sdouble FIGURE_WIDTH  = 240.0_sd;
const sdouble FIGURE_HEIGHT = 120.0_sd;
/// The side of the sticky note's box, in points.
const sdouble NOTE_SIZE = 20.0_sd;
} // namespace

GuidePages::GuidePages() {
}

GuidePages::~GuidePages() = default;

sint GuidePages::pageCount(sunused const PageSetup& page) {
   return(SampleDocument::PAGE_COUNT);
}

void GuidePages::paintPage(Canvas& canvas, sint index, const PageSetup& page) {
   const sdouble headingSize = index == 0_si ? 26.0_sd : 18.0_sd;
   const Font    heading(Typeface::sansSerif(), headingSize);
   const Font    body(Typeface::serif(), 11.0_sd);
   const Font    caption(Typeface::sansSerif(), 9.0_sd);
   const Paint   ink(Color::black());
   const Paint   faint(Color::of(0.45_sd, 0.45_sd, 0.45_sd));
   const Color   blue = Color::of(0.2_sd, 0.4_sd, 0.8_sd);

   canvas.drawText(TextLayout::shape(headingOf(index), heading), Point(0.0_sd, headingSize), ink);
   canvas.drawLine(Point(0.0_sd, headingSize + 10.0_sd), Point(page.textWidth(), headingSize + 10.0_sd),
                   Pen(blue, 0.75_sd));
   const Array<String> lines = linesOf(index);
   sdouble             y     = headingSize + 36.0_sd;

   for (sint i = 0_si; i < lines.length(); ++i) {
      if (!lines[i].isEmpty()) {
         canvas.drawText(TextLayout::shape(lines[i], body), Point(0.0_sd, y), ink);
      }
      y += lines[i].isEmpty() ? LINE_HEIGHT / 2.0_sd : LINE_HEIGHT;
   }
   if (index == 0_si) {
      const Rectangle frame = figureFrame();
      const Rectangle link  = linkBox();

      canvas.fillRectangle(frame, Paint(Color::of(0.93_sd, 0.95_sd, 1.0_sd)));
      canvas.strokeRectangle(frame, Pen(blue, 1.0_sd));
      canvas.drawLine(Point(frame.x(), frame.bottom()), Point(frame.right(), frame.y()), Pen(blue, 1.5_sd));
      canvas.drawLine(Point(frame.x(), frame.y()), Point(frame.right(), frame.bottom()),
                      Pen(blue.withAlpha(0.4_sd), 1.5_sd));
      canvas.drawText(TextLayout::shape(
                         "Figure 1: a filled and stroked rectangle and two lines. This caption links to page 3."_s,
                         caption), Point(link.x(), link.bottom() - 3.0_sd), faint);
   }
   canvas.drawText(TextLayout::shape(String::format("{} - page {} of {}"_s, SampleDocument::TITLE, index + 1_si,
                                                    SampleDocument::PAGE_COUNT), caption),
                   Point(0.0_sd, page.textHeight() + 30.0_sd), faint);
}

Rectangle GuidePages::figureFrame() {
   return(Rectangle(0.0_sd, FIGURE_TOP, FIGURE_WIDTH, FIGURE_HEIGHT));
}

Rectangle GuidePages::linkBox() {
   return(Rectangle(0.0_sd, FIGURE_TOP + FIGURE_HEIGHT + 6.0_sd, 400.0_sd, 14.0_sd));
}

Rectangle GuidePages::noteBox(const PageSetup& page) {
   return(Rectangle(page.textWidth() - NOTE_SIZE, 4.0_sd, NOTE_SIZE, NOTE_SIZE));
}

String GuidePages::headingOf(sint index) {
   switch (index) {
   case 0_si:
      return("PDF Playground"_s);

   case 1_si:
      return("Pages and text"_s);

   default:
      return("Annotations and bookmarks"_s);
   }
}

Array<String> GuidePages::linesOf(sint index) {
   switch (index) {
   case 0_si:
      return(Array<String>::of(
                "A sample document made by this playground itself: painted on a Canvas and"_s,
                "written through the ui module's PdfPrinter, then edited through the pdf module,"_s,
                "which set its title and author, wrote bookmarks, and put three annotations here."_s,
                String::EMPTY,
                "Pick a page on the left, or a bookmark. The Page tab draws the page from what"_s,
                "PdfDocumentTextExtractor recovers: every word at its own position and size, and"_s,
                "each annotation's rectangle. The other tabs show the page's text, its content"_s,
                "stream operator by operator, the objects behind it, its annotations and form"_s,
                "fields, and the document's own facts."_s,
                String::EMPTY,
                "Open a PDF of your own from the File menu, or give its path on the command"_s,
                "line. Save As writes the document back through PdfDocument::save()."_s));

   case 1_si:
      return(Array<String>::of(
                "A PDF page is a content stream: instructions that choose a font, move a pen"_s,
                "and show strings. Nothing in it says where a word ends or a line breaks."_s,
                "PdfTextExtractor reads the glyphs back with their positions and groups them"_s,
                "into words and lines by the gaps between them."_s,
                String::EMPTY,
                "The Text tab shows the result for this page. The Content Stream tab shows the"_s,
                "instructions it was read from, one operation to a line."_s,
                String::EMPTY,
                "Numbers in columns, to see the grouping keep them apart:"_s,
                String::EMPTY,
                "    Quarter        Pages      Objects"_s,
                "    First             12          148"_s,
                "    Second            15          190"_s,
                "    Third              9          121"_s));

   default:
      return(Array<String>::of(
                "Bookmarks are the document's outline. PdfOutlineWriter wrote the ones on the"_s,
                "left, each pointing at a page with a Fit destination, and PdfOutline reads"_s,
                "them back as a tree."_s,
                String::EMPTY,
                "Annotations sit in a page's /Annots array. The first page carries a sticky"_s,
                "note, a square around the figure, and a link to this page. The Annotations"_s,
                "tab lists each with its type, rectangle and contents, and the Page tab draws"_s,
                "their rectangles over the text."_s,
                String::EMPTY,
                "The Document tab names the file's version, its number of objects, the"_s,
                "information dictionary, and any issue the parser noted while reading."_s));
   }
}
} // namespace com::example::pdfplayground
