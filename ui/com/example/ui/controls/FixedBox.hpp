// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a box that holds one child at a fixed width, height or both -- BrowserViewPlayground's scrolling page.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_FIXEDBOX_HPP
#define COM_EXAMPLE_UI_CONTROLS_FIXEDBOX_HPP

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

/** @brief Holds one child at a fixed width, height, or both; a zero takes what is offered. */
class FixedBox final : public Container {
public:
   /// Makes an empty box that takes what it is offered; of() is the way to make one that holds something.
   FixedBox();

   /** @brief A box holding @p child at @p width and @p height, a zero taking what the parent offers. */
   static SafePointer<Component> of(SafePointer<Component> child, sdouble width, sdouble height);

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data {
      SafePointer<Component> dChild{ null };
      sdouble                dWidth  = 0.0_sd;
      sdouble                dHeight = 0.0_sd;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_FIXEDBOX_HPP
