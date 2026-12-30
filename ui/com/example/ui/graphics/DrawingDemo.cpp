// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: everything a canvas draws, in one paint callback.
//
// Custom rendering happens in onPaint, against a Canvas the toolkit supplies
// and owns. This one draws each thing a canvas can do, panel by panel:
// rectangles and rounded rectangles, the shapes a path builder makes --
// ellipses, arcs, wedges, ring segments, polygons -- strokes with their caps,
// joins and dash patterns, linear and radial gradients, text laid out by the
// shaper, and what save/restore, transform and both kinds of clip -- a
// rectangle, and any path at all -- do to all of it. The window scrolls when
// it is smaller than the drawing.
#include "com/example/ui/graphics/Drawing.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::graphics;

namespace com::example::ui::graphics {

/** @brief Opens a window whose one component draws every canvas operation. */
class DrawingDemo {
public:
   static void main(sunused const Array<String>& args) {
      SafePointer<SrishtiWindow> shell =
         SafePointer<SrishtiWindow>::create("Drawing"_s);

      shell->setSubtitle("Everything a canvas draws, in one paint callback"_s);
      // The drawing asks for 900 by 700 and the window's title, subtitle and
      // status bar take their share of 760, so at the window's opening size the
      // last panel, "Text", would fall below the bottom edge. A scroll view
      // keeps every panel reachable at any window size.
      shell->setContent(SafePointer<Component>(SafePointer<ScrollView>::create(
                                                  SafePointer<Component>(SafePointer<Drawing>::create()))));
      shell->setStatusText("Shapes, strokes, paths, gradients, clipping to a "
                           "rectangle and to a path, transforms and text"_s);
      shell->setCentredBounds(960.0_sd, 760.0_sd);
      shell->open();
   }
};
} // namespace com::example::ui::graphics

SRISHTI_UI_MAIN(com::example::ui::graphics::DrawingDemo)
