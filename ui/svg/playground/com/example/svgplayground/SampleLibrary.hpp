/*
 * The SVG documents the playground shows.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_SAMPLELIBRARY_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_SAMPLELIBRARY_HPP

#include "com/example/svgplayground/Sample.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using com::srishticpp::lang::Array;
using com::srishticpp::lang::String;
/// @endcond

/**
 * @brief The SVG documents the playground shows, one per feature of the
 *        static profile, as source text.
 *
 * @details A static-only utility. Each sample is embedded text, so the example
 * reads no file; each uses only what the static SVG profile covers -- shapes,
 * the whole path grammar, linear and radial gradients with their transforms
 * and spread modes, clip paths, luminance masks, symbols and `use`, and filled
 * text -- so what it shows is the renderer's own work rather than a skipped
 * element. Text is filled, never stroked, in that profile: the Text sample's
 * outline and shadow are copies of the text drawn behind it.
 *
 * @par Usage
 * @code
 *   const Array<Sample> samples = SampleLibrary::all();
 *   samples[0_si].name();                                      // "Landscape"
 *   SvgDocument::parse(samples[1_si].source()).title();       // "Basic shapes"
 * @endcode
 *
 * @since SCPP1.0
 */
class SampleLibrary final {
public:

   /**
    * @brief Returns every sample, in the order the playground's tabs show them.
    * @return Landscape, Shapes, Gradients, Paths, Text, Clipping, Masks and Symbols.
    * @par Usage
    * @code
    *   SampleLibrary::all().length();   // 8
    * @endcode
    */
   static Array<Sample> all();

   /**
    * @brief Returns the landscape: a gradient sky, a radial sun, hills drawn
    *        with curves, a clip path, a mask, a symbol used twice, text with a
    *        tspan, and group opacity, all in one picture.
    * @return The SVG source, 120 by 80 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::landscape()).title();   // "Badge"
    * @endcode
    */
   static String landscape();

   /**
    * @brief Returns the basic shapes: circles, ellipses turned by a transform,
    *        rectangles square and rotated, triangles, a line and a polyline.
    * @return The SVG source, 240 by 160 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::shapes()).title();   // "Basic shapes"
    * @endcode
    */
   static String shapes();

   /**
    * @brief Returns the gradients: linear and radial fills, a gradient turned
    *        by its transform and reflected, and a radial one repeated in rings.
    * @return The SVG source, 240 by 140 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::gradients()).title();   // "Gradients"
    * @endcode
    */
   static String gradients();

   /**
    * @brief Returns the paths: cubic and quadratic curves with their smooth
    *        forms, and the four elliptical arcs between two points, each with
    *        its control points marked and its commands named.
    * @return The SVG source, 240 by 160 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::paths()).title();   // "Paths and arcs"
    * @endcode
    */
   static String paths();

   /**
    * @brief Returns the text: heavy lettering outlined and shadowed by copies
    *        of itself under a gradient fill, the three anchors on a guide,
    *        and a line of tspans changing weight, style and colour.
    * @return The SVG source, 240 by 160 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::text()).title();   // "Text"
    * @endcode
    */
   static String text();

   /**
    * @brief Returns the clipping: overlapping translucent shapes under group
    *        opacity, and stripes clipped by an even-odd star.
    * @return The SVG source, 240 by 140 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::clipping()).title();   // "Clipping and opacity"
    * @endcode
    */
   static String clipping();

   /**
    * @brief Returns the masks: a scene faded by a gradient mask, a spotlight,
    *        and lettering cut out of a solid card.
    * @return The SVG source, 240 by 140 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::masks()).title();   // "Masks"
    * @endcode
    */
   static String masks();

   /**
    * @brief Returns the symbols: a dozen icons, each defined once as a
    *        `symbol` and placed on coloured discs by `use`.
    * @return The SVG source, 240 by 180 user units.
    * @par Usage
    * @code
    *   SvgDocument::parse(SampleLibrary::symbols()).title();   // "Symbols and reuse"
    * @endcode
    */
   static String symbols();

private:
   SampleLibrary() = delete;
};
} // namespace com::example::svgplayground

#endif
