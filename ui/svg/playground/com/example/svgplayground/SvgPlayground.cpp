// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the SVG Playground. Eight samples -- a landscape, shapes,
// gradients, paths and arcs, text, clipping, masks and symbols -- in tabs and
// a gallery, each drawn as vectors by SvgView beside the same document
// rasterised by SvgRenderer::rasterize, on a checkered ground that shows what
// is transparent. The rendering controls size both panes alike: fit, fill,
// stretch, or a 25-800% zoom with the two panes panning together; the bitmap
// is rasterised again at 1, 2, 4 or 8 times the document's size. Beside them,
// the document's facts, its outline from SvgDocument::outline() with what the
// profile skipped, timings of parsing, rasterising and repainting, and its
// source. "Open SVG..." reads a file of your own -- or run it with one's path
// -- and "Export PNG..." writes the bitmap.
// Each class is a header and a source side by side in its package folder,
// com/example/svgplayground/, as a Java class is.
#include "com/example/svgplayground/PlaygroundWindow.hpp"
#include "com/srishticpp/ui/Application.hpp"
#include "com/srishticpp/ui/UiMain.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::ui::Application;

namespace com::example::svgplayground {

/// The playground's entry point: opens its window.
class SvgPlayground {
public:
   static void main(const Array<String>& args) {
      PlaygroundWindow::open(args);
   }
};
} // namespace com::example::svgplayground

SRISHTI_UI_MAIN(com::example::svgplayground::SvgPlayground)
