/*
 * What the shown document is, and its source: two tabs beside the rendering controls.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_DOCUMENTPANEL_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_DOCUMENTPANEL_HPP

#include "com/example/svgplayground/Sample.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::svg::SvgDocument;
/// @endcond

/**
 * @brief What the shown document is, beside the rendering controls: an
 *        "About this document" tab, an "Inspector" tab with its outline, a
 *        "Timings" tab, and an "SVG source" tab.
 *
 * @details Every line of the About tab is read from the sample and the
 * document it is given -- what the sample exercises, the document's title,
 * element count and size, and what 100% zoom means for it -- never written for
 * one sample, so a newly chosen document describes itself. The bitmap line is
 * the window's to say, since only it knows the zoom and resolution. The
 * Inspector counts the document's outline and writes it out an element to a
 * line, the skipped ones marked (`OutlineReport`). The Timings tab measures
 * nothing itself: its button runs what `setMeasureAction()` was given, and
 * `setTimings()` shows the figures. The source tab shows the SVG text as
 * XML, read-only. Laid out in a row, the
 * panel asks for no width of its own, so it and its neighbour share the row
 * equally. It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<DocumentPanel> panel = SafePointer<DocumentPanel>::create(sample, document);
 *   panel->setBitmapNote("Bitmap 240 x 160 px (2x), scaled to the pane"_s);
 *   row->addChild(SafePointer<Component>(panel));   // "Badge" -- 24 elements, 120 x 80 user units
 * @endcode
 *
 * @since SCPP1.0
 */
class DocumentPanel final : public Container {
public:

   /**
    * @brief Creates the panel for @p sample, whose parsed document is @p document.
    * @param sample The sample shown.
    * @param document Its document, already parsed.
    * @par Usage
    * @code
    *   SafePointer<DocumentPanel>::create(sample, SvgDocument::parse(sample.source()));
    * @endcode
    */
   DocumentPanel(Sample sample, SvgDocument document);

   /**
    * @brief Creates the null-state panel.
    * @param value The null marker.
    */
   DocumentPanel(snull value);

   /// Destroys the panel.
   ~DocumentPanel() override;

   /**
    * @brief Describes @p sample, and shows its source, in place of the one before.
    * @param sample The sample now shown.
    * @param document Its document, already parsed.
    * @par Usage
    * @code
    *   panel->setDocument(next, SvgDocument::parse(next.source()));   // its facts and source, at once
    * @endcode
    */
   void setDocument(Sample sample, SvgDocument document);

   /**
    * @brief Sets what the Timings tab's Measure button runs.
    * @param action Run on the UI thread when the button is pressed.
    * @par Usage
    * @code
    *   panel->setMeasureAction(Function<void()>([panel]() mutable {
    *      panel->setTimings(Array<String>::of("Parse 0.120 ms"_s));
    *   }));
    * @endcode
    */
   void setMeasureAction(Function<void()> action);

   /**
    * @brief Shows @p lines in the Timings tab, a figure to a line.
    * @param lines The figures; replaced, not added to, by each call.
    */
   void setTimings(Array<String> lines);

   /**
    * @brief Sets the line that says how the bitmap is drawn.
    * @param value The line; empty for none.
    */
   void setBitmapNote(String value);

   /**
    * @brief Returns whether this is the null-state panel.
    * @return `true` for the panel made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the tabs in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::svgplayground

#endif
