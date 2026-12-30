// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: BrowserViewPlayground's two panes -- page and controls side by side, or stacked on a narrow screen.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_PAGEANDSIDE_HPP
#define COM_EXAMPLE_UI_CONTROLS_PAGEANDSIDE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/**
 * @brief The page and the controls: side by side in a wide window, and on a phone held upright the controls below
 *        the page, in a pane of their own that scrolls, so the page keeps the width of the screen.
 */
class PageAndSide final : public Container {
public:
   /// Makes an empty pair of panes; of() is the way to make one that holds something.
   PageAndSide();

   /** @brief Lays out @p page and @p side: side by side when the window is wide enough, else stacked. */
   static SafePointer<Component> of(SafePointer<Component> page, SafePointer<Component> side);

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   /// The controls' width beside the page; a window narrower than twice this puts them below it.
   static constexpr sdouble SIDE_WIDTH = 330.0_sd;
   static constexpr sdouble GAP        = 10.0_sd;

   /** The page's rectangle, then the controls'. */
   static Array<Rectangle> parts(sdouble width, sdouble height);

   struct Data {
      SafePointer<Component> dPage{ null };
      SafePointer<Component> dSide{ null };
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_PAGEANDSIDE_HPP
