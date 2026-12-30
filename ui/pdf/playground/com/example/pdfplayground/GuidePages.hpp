/*
 * The PDF Playground sample guide's pages, painted for PdfPrinter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PDFPLAYGROUND_GUIDEPAGES_HPP
#define COM_EXAMPLE_PDFPLAYGROUND_GUIDEPAGES_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"
#include "com/srishticpp/ui/print/PageSetup.hpp"
#include "com/srishticpp/ui/print/Printable.hpp"

namespace com::example::pdfplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::graphics::Canvas;
using com::srishticpp::ui::print::PageSetup;
using com::srishticpp::ui::print::Printable;
/// @endcond

/**
 * @brief The sample guide's pages, painted for `PdfPrinter`.
 *
 * @details A heading, a rule, the paragraphs of one page, and on the first page a figure drawn with fills,
 * strokes and lines so the content stream has path operators as well as text. The canvas's origin is the top
 * left of the box the page setup's margins leave, in points. `figureFrame()`, `linkBox()` and `noteBox()` say
 * where the figure, its caption and the sticky note were painted, so `SampleDocument` can put its annotations
 * over them. Stateless.
 *
 * @par Usage
 * @code
 *   const PrintJob job(SampleDocument::TITLE, SafePointer<Printable>(SafePointer<GuidePages>::create()), paper);
 * @endcode
 *
 * @since SCPP1.0
 */
class GuidePages final : public Printable, public DefaultObject {
public:
   /// The guide; it holds nothing.
   GuidePages();

   ~GuidePages() override;

   /// Always `SampleDocument::PAGE_COUNT`, whatever the paper.
   sint pageCount(const PageSetup& page) override;

   /// Paints page @p index on @p canvas, within @p page's margins.
   void paintPage(Canvas& canvas, sint index, const PageSetup& page) override;

   /// The figure's frame on the first page, in the canvas's points.
   static Rectangle figureFrame();

   /// The caption under the figure, which the link annotation covers.
   static Rectangle linkBox();

   /// Where the sticky note sits: the top right corner of the text area.
   static Rectangle noteBox(const PageSetup& page);

private:
   /// The heading of page @p index.
   static String headingOf(sint index);

   /// The lines of page @p index; an empty line is half a line of space.
   static Array<String> linesOf(sint index);
};
} // namespace com::example::pdfplayground

#endif // COM_EXAMPLE_PDFPLAYGROUND_GUIDEPAGES_HPP
