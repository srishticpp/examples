/*
 * What a document's outline says, in a line and as an indented tree.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_OUTLINEREPORT_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_OUTLINEREPORT_HPP

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/svg/SvgElement.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using com::srishticpp::lang::String;
using com::srishticpp::ui::svg::SvgElement;
/// @endcond

/**
 * @brief What a document's outline says: a line counting what it holds, and
 *        the tree of its elements, one to a line and indented by depth.
 *
 * @details A static-only utility over `SvgDocument::outline()`: every figure
 * is counted from the elements as they were read, never written for a
 * sample, so an opened document reports itself as faithfully as a built-in
 * one -- the elements the profile skipped included, which is what a document
 * from a drawing tool most needs to say.
 *
 * @par Usage
 * @code
 *   SvgElement root = SvgDocument::parse(SampleLibrary::landscape()).outline();
 *   OutlineReport::summary(root);   // "24 elements, nothing skipped: 2 gradients, 1 clip path, ..."
 *   OutlineReport::tree(root);      // "svg\n  title\n  defs\n    linearGradient #sky\n..."
 * @endcode
 *
 * @since SCPP1.0
 */
class OutlineReport final {
public:

   /**
    * @brief Counts what the outline holds below @p root.
    * @param root The outline's root; the null-state element for an empty document.
    * @return The element count and how many were skipped, then each kind the
    *         playground's samples show that the document holds -- gradients,
    *         clip paths, masks, symbols with their uses, texts -- a kind it
    *         holds none of left out; `"No elements"` for an empty document.
    * @par Usage
    * @code
    *   OutlineReport::summary(SvgElement(null));   // "No elements"
    * @endcode
    */
   static String summary(SvgElement root);

   /**
    * @brief Writes the outline as a tree, an element to a line.
    * @param root The outline's root.
    * @return Each element's name, `#id` where it has one, and `(skipped)`
    *         where the profile skipped it, indented two spaces a level;
    *         `String::EMPTY` for an empty document.
    * @par Usage
    * @code
    *   OutlineReport::tree(SvgDocument::parse("<svg xmlns='http://www.w3.org/2000/svg'><g id='a'/></svg>"_s)
    *                          .outline());   // "svg\n  g #a"
    * @endcode
    */
   static String tree(SvgElement root);

private:
   OutlineReport() = delete;
};
} // namespace com::example::svgplayground

#endif
