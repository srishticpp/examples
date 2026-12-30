// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/svgplayground/Placement.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::svgplayground {
using namespace com::srishticpp::lang;

Rectangle Placement::place(Size content, Rectangle box, Sizing sizing) {
   if (sizing == Sizing::STRETCH || sizing == Sizing::ZOOM || content.width() <= 0.0_sd ||
       content.height() <= 0.0_sd) {
      return(box);
   }
   const sdouble across = box.width() / content.width();
   const sdouble down   = box.height() / content.height();
   const sdouble scale  = sizing == Sizing::FIT ? Math::min(across, down) : Math::max(across, down);
   const sdouble width  = content.width() * scale;
   const sdouble height = content.height() * scale;

   // Centred, as both views centre what they place.
   return(Rectangle(box.x() + (box.width() - width) / 2.0_sd, box.y() + (box.height() - height) / 2.0_sd,
                    width, height));
}
} // namespace com::example::svgplayground
