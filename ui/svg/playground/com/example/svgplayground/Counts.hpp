/*
 * What one walk of an SVG document's outline counts, for the SVG Playground's summary.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_COUNTS_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_COUNTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/svg/SvgElement.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::svg::SvgElement;
/// @endcond

/**
 * @brief What one walk of an SVG document's outline counts: its elements, those the profile skipped, and each
 * kind `OutlineReport::summary()` names.
 *
 * @details Made once by `of()` and read only after; the root itself is not counted, only what is under it.
 *
 * @par Usage
 * @code
 *   const Counts counts = Counts::of(document.outline());
 *   counts.masks();   // how many <mask> elements the document holds
 * @endcode
 *
 * @since SCPP1.0
 */
class Counts final : public DefaultObject {
public:

   /**
    * @brief Counts everything under @p root.
    * @param root The outline's root element.
    * @return The counts.
    */
   static Counts of(const SvgElement& root);

   ~Counts() override;

   /// Every element under the root.
   sint elements() const;

   /// Linear and radial gradients.
   sint gradients() const;

   /// Clip paths.
   sint clips() const;

   /// Masks.
   sint masks() const;

   /// Symbols.
   sint symbols() const;

   /// `<use>` elements: how often something is drawn again.
   sint uses() const;

   /// Text elements.
   sint texts() const;

   /// Elements outside the static profile, which the renderer skipped.
   sint skipped() const;

private:
   /// The counts, one a kind.
   struct Data;

   SafePointer<Data> mData;

   Counts();

   /// Adds what is under @p element to @p data, and what is under each of its children.
   static void count(const SvgElement& element, Data& data);
};
} // namespace com::example::svgplayground

#endif // COM_EXAMPLE_SVGPLAYGROUND_COUNTS_HPP
