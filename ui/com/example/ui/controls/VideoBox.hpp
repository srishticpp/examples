// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the fixed-height box BrowserViewFormDemo puts its BrowserView in, so a form can place it like any field.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_VIDEOBOX_HPP
#define COM_EXAMPLE_UI_CONTROLS_VIDEOBOX_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/** @brief Holds one child at a fixed height and whatever width it is offered. */
class VideoBox final : public Container {
public:
   /// The width a box asks for when its parent offers it no bound.
   static constexpr sdouble FIELD_WIDTH = 420.0_sd;

   /// The box's one fixed height: 16:9 at FIELD_WIDTH.
   static constexpr sdouble VIDEO_HEIGHT = 236.0_sd;

   /// Makes an empty box; of() is the way to make one that holds something.
   VideoBox();

   /** @brief A box holding @p child at VIDEO_HEIGHT and whatever width it is offered. */
   static SafePointer<Component> of(SafePointer<Component> child);

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data {
      SafePointer<Component> dChild{ null };
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_VIDEOBOX_HPP
