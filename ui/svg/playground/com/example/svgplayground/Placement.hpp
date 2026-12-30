/*
 * Where a picture lands in a box under each sizing.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_PLACEMENT_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_PLACEMENT_HPP

#include "com/example/svgplayground/Sizing.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief Where a picture lands in a box: the arithmetic `SvgView` and
 *        `ImageView` apply under their scale modes, for the bounds overlay.
 *
 * @details A static-only utility; the views place the picture themselves, and
 * this answers the same rectangle so the overlay can outline it. Every sizing
 * but `STRETCH` and `ZOOM` keeps the picture's proportions and centres it.
 *
 * @par Usage
 * @code
 *   const Rectangle box(0.0_sd, 0.0_sd, 240.0_sd, 240.0_sd);
 *   Placement::place(Size(120.0_sd, 80.0_sd), box, Sizing::FIT);
 *   // Rectangle[x=0.0, y=40.0, width=240.0, height=160.0]
 *   Placement::place(Size(120.0_sd, 80.0_sd), box, Sizing::STRETCH);   // the box itself
 * @endcode
 *
 * @since SCPP1.0
 */
class Placement final {
public:

   /**
    * @brief Returns where a picture of @p content size lands in @p box.
    * @param content The picture's own size.
    * @param box The box it is placed in, in the box's coordinates.
    * @param sizing How it is placed; `ZOOM` and `STRETCH` fill the box.
    * @return The picture's rectangle; it overflows @p box under `FILL`, and is
    *         @p box itself for an empty picture.
    * @par Usage
    * @code
    *   Placement::place(Size(120.0_sd, 80.0_sd), Rectangle(0.0_sd, 0.0_sd, 240.0_sd, 240.0_sd), Sizing::FILL);
    *   // Rectangle[x=-60.0, y=0.0, width=360.0, height=240.0]
    * @endcode
    */
   static Rectangle place(Size content, Rectangle box, Sizing sizing);

private:
   Placement() = delete;
};
} // namespace com::example::svgplayground

#endif
