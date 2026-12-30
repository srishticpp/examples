/*
 * An SVG document rasterised by the SVG Playground, and the multiple of its size it was drawn at.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/svgplayground/Picture.hpp"

#include "com/example/svgplayground/RenderingControls.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/IllegalArgumentException.hpp"
#include "com/srishticpp/ui/svg/SvgRenderer.hpp"

namespace com::example::svgplayground {
using com::srishticpp::ui::graphics::Image;
using com::srishticpp::ui::svg::SvgRenderer;

struct Picture::Data {
   Image   dImage{ null };
   sdouble dMultiple = 0.0_sd;
};

Picture::Picture() : mData(SafePointer<Data>::create()) {
}

Picture::~Picture() = default;

Picture Picture::of(const SvgDocument& document, sdouble wanted) {
   const Array<sdouble> multiples = RenderingControls::resolutions();
   Picture picture;

   for (sint i = multiples.length() - 1_si; i >= 0_si; --i) {
      if (multiples[i] > wanted) {
         continue;
      }
      try {
         picture.mData->dImage    = SvgRenderer::rasterize(document, document.size(), multiples[i]);
         picture.mData->dMultiple = multiples[i];
         return(picture);
      } catch (const IllegalArgumentException&) {
         // Past the rasterizer's limits at this multiple: a smaller one may do.
      }
   }
   return(picture);
}

Image Picture::image() const {
   return(mData->dImage);
}

sdouble Picture::multiple() const {
   return(mData->dMultiple);
}
} // namespace com::example::svgplayground
