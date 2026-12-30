/*
 * The Rich Text Editor's outline as a drawer over the document on a narrow window.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/richtexteditor/OutlineDrawer.hpp"

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::richtexteditor {
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::theme;

namespace {
/// The drawer's width where the window has room for it.
constexpr sdouble DRAWER_WIDTH = 320.0_sd;
/// The most of a narrow window the drawer takes: the document still shows at its side, to be tapped back to.
constexpr sdouble DRAWER_SHARE = 0.85_sd;
} // namespace

OutlineDrawer::OutlineDrawer() : Container() {
}

OutlineDrawer::~OutlineDrawer() = default;

Size OutlineDrawer::onMeasure(Constraints constraints) {
   const sdouble room   = constraints.hasBoundedWidth() ? constraints.maximumWidth() : DRAWER_WIDTH;
   const sdouble width  = Math::min(DRAWER_WIDTH, room * DRAWER_SHARE);
   const sdouble height = constraints.hasBoundedHeight() ? constraints.maximumHeight() : 0.0_sd;

   for (sint i = 0_si; i < childCount(); ++i) {
      (void)childAt(i)->measure(Constraints::tight(Size(width, height)));
   }
   return(constraints.constrain(Size(width, height)));
}

void OutlineDrawer::onArrange(Rectangle localBounds) {
   for (sint i = 0_si; i < childCount(); ++i) {
      childAt(i)->arrange(Rectangle(0.0_sd, 0.0_sd, localBounds.width(), localBounds.height()));
   }
}

void OutlineDrawer::onPaint(Canvas& canvas) {
   const Rectangle area(0.0_sd, 0.0_sd, bounds().width(), bounds().height());
   const Theme     current = ThemeManager::theme();

   canvas.fillRectangle(area, Paint(current.color(ThemeColorToken::SURFACE)));
   canvas.strokeRectangle(area, Pen(current.color(ThemeColorToken::BORDER), 1.0_sd));
   Container::onPaint(canvas);
}
} // namespace com::example::richtexteditor
