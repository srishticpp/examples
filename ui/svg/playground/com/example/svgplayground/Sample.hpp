/*
 * One SVG document the playground offers: its name, what it shows, and its source.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_SAMPLE_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_SAMPLE_HPP

#include "com/srishticpp/lang/HashCode.hpp"
#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief One SVG document the playground offers: the name its tab carries,
 *        a line saying what it exercises, and its source text.
 *
 * @details An immutable value: copies share one sample and nothing changes it
 * once made. Two samples are equal when their names and sources are.
 *
 * @par Usage
 * @code
 *   Sample shapes("Shapes"_s, "Rectangles, circles, ellipses, lines and polygons"_s, svgText);
 *   shapes.name();                             // "Shapes"
 *   SvgDocument::parse(shapes.source());       // the document it shows
 * @endcode
 *
 * @since SCPP1.0
 */
class Sample final : public Object {
public:

   /**
    * @brief Creates a sample.
    * @param name The tab's name for it.
    * @param summary What it exercises, in a line.
    * @param source The SVG source text.
    * @par Usage
    * @code
    *   Sample("Text"_s, "Anchors, weights and tspans"_s, svgText).summary();   // "Anchors, weights and tspans"
    * @endcode
    */
   Sample(String name, String summary, String source);

   /**
    * @brief Creates the null-state sample.
    * @param value The null marker.
    */
   Sample(snull value);

   /// Releases this handle on the sample.
   ~Sample() override;

   /**
    * @brief Returns the tab's name for the sample.
    * @return The name.
    */
   String name() const;

   /**
    * @brief Returns what the sample exercises.
    * @return A line of description.
    */
   String summary() const;

   /**
    * @brief Returns the SVG source text.
    * @return The source, as `SvgDocument::parse` reads it.
    */
   String source() const;

   /**
    * @brief Returns whether @p other is a sample of the same name and source.
    * @param other The object compared.
    * @return `true` when both name and source are equal.
    * @par Usage
    * @code
    *   Sample("A"_s, "x"_s, "<svg/>"_s).equals(Sample("A"_s, "y"_s, "<svg/>"_s));   // true
    * @endcode
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief Returns a hash consistent with `equals()`.
    * @return The hash of the name and source; `HashCode::ZERO` for the null state.
    */
   HashCode hashCode() const override;

   /**
    * @brief Returns the sample's name.
    * @return The name, or `"null"` for the null state.
    */
   String toString() const override;

   /**
    * @brief Returns whether this is the null-state sample.
    * @return `true` for the sample made with `null`.
    */
   sbool isNull() const override;

private:
   struct Data {
      String dName;
      String dSummary;
      String dSource;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::svgplayground

#endif
