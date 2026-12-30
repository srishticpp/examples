/*
 * How the playground's two panes size the picture they show.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_SIZING_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_SIZING_HPP

namespace com::example::svgplayground {
/**
 * @brief How both panes size the picture: placed in the pane, or zoomed.
 *
 * @details The first three place the document in the pane the way `SvgView`
 * and `ImageView` do under the scale mode of the same name. `ZOOM` sizes it at
 * the zoom factor times its own size instead, inside a scroll view, so both
 * panes show it at exactly the same magnification.
 *
 * @since SCPP1.0
 */
enum class Sizing {
   FIT,       ///< Whole picture in the pane, aspect kept.
   FILL,      ///< Pane covered, aspect kept, the overflow cut off.
   STRETCH,   ///< Pane filled exactly, aspect ignored.
   ZOOM       ///< The document's own size times the zoom, scrolled.
};
} // namespace com::example::svgplayground

#endif
