/*
 * The SVG Playground window: two panes over one document, and their controls.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_PLAYGROUNDWINDOW_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_PLAYGROUNDWINDOW_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using com::srishticpp::lang::Array;
using com::srishticpp::lang::String;
/// @endcond

/**
 * @brief Opens the SVG Playground: one document drawn as vectors by an
 *        `SvgView` beside the same document rasterised by
 *        `SvgRenderer::rasterize`, under shared rendering controls.
 *
 * @details A static-only utility. Both panes take the same sizing and zoom,
 * so they always show the document at one size; under zoom they scroll
 * together. The bitmap is rasterised again whenever its resolution changes,
 * and its caption says how large it is.
 *
 * @par Usage
 * @code
 *   // in the application's main, which SRISHTI_UI_MAIN runs on the UI thread
 *   PlaygroundWindow::open(args);   // the window, centred, at the landscape sample
 * @endcode
 *
 * @since SCPP1.0
 */
class PlaygroundWindow final {
public:

   /**
    * @brief Builds the window and opens it.
    * @details Call on the UI thread, from the function `Application::run` is
    *          given; the window stays open until it is closed.
    * @param arguments The user's arguments as `SRISHTI_MAIN` gives them, the
    *        program not among them: the first names an SVG file to open at
    *        once, in a tab of its own; without one the landscape is shown.
    * @par Usage
    * @code
    *   PlaygroundWindow::open(Array<String>::of("drawing.svg"_s));
    * @endcode
    */
   static void open(Array<String> arguments);

private:
   PlaygroundWindow() = delete;
};
} // namespace com::example::svgplayground

#endif
