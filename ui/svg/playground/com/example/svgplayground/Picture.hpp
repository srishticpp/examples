/*
 * An SVG document rasterised by the SVG Playground, and the multiple of its size it was drawn at.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_PICTURE_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_PICTURE_HPP

#include "com/srishticpp/ui/graphics/Image.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/svg/SvgDocument.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::svg::SvgDocument;
/// @endcond

/**
 * @brief A document rasterised, and at which multiple of its own size.
 *
 * @details The multiple is the one asked for, or the largest of `RenderingControls::resolutions()` below it the
 * rasterizer will take; when none will, the image is a null `Image` and the multiple 0. Read only once made.
 *
 * @par Usage
 * @code
 *   const Picture picture = Picture::of(document, 4.0_sd);
 *   if (!picture.image().isNull()) {
 *      bitmap->setImage(picture.image());   // drawn at picture.multiple() times the document's size
 *   }
 * @endcode
 *
 * @since SCPP1.0
 */
class Picture final : public DefaultObject {
public:

   /**
    * @brief Rasterises @p document at @p wanted times its size, or the largest multiple below that it can.
    * @param document The document to draw.
    * @param wanted The multiple asked for.
    * @return The picture, its image null when no multiple was within the rasterizer's limits.
    */
   static Picture of(const SvgDocument& document, sdouble wanted);

   ~Picture() override;

   /// The bitmap, or a null `Image` when the document could not be rasterised at any multiple.
   com::srishticpp::ui::graphics::Image image() const;

   /// The multiple of the document's size the bitmap was drawn at; 0 when there is none.
   sdouble multiple() const;

private:
   /// The bitmap and its multiple.
   struct Data;

   SafePointer<Data> mData;

   Picture();
};
} // namespace com::example::svgplayground

#endif // COM_EXAMPLE_SVGPLAYGROUND_PICTURE_HPP
