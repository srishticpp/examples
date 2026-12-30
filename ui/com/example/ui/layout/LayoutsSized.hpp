// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A container of a fixed height holding one component, so the layouts example
// can show a scroll view or split view without it squeezing the rest of the page.
#pragma once

#ifndef COM_EXAMPLE_UI_LAYOUT_LAYOUTSSIZED_HPP
#define COM_EXAMPLE_UI_LAYOUT_LAYOUTSSIZED_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::layout {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
/// @endcond

/**
 * @brief A box of a given height with one thing in it.
 *
 * @details A container asks its children how tall they want to be, and a
 * scroll view or a split view answers "as tall as you like". Panels that hold
 * one are told a height here, so the rest of the page is not squeezed to make
 * room for them -- squeezed, a container does not reflow, it is simply cut
 * off at the bottom, which is what a row of half-drawn cards means.
 */
class LayoutsSized final : public Container {
public:

   /**
    * @brief Makes a box @p height tall around @p content.
    *
    * @param content the one component the box holds
    * @param height the height the box always asks for
    */
   LayoutsSized(SafePointer<Component> content, sdouble height);

   /** @brief Makes the null-state box. */
   LayoutsSized(snull);

   ~LayoutsSized() override = default;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   /// Adds the content on first use: a container takes children only once a SafePointer owns it.
   void attach();

   struct Data {
      SafePointer<Component> dContent{ null };
      sdouble                dHeight{ 0.0_sd };
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::layout

#endif // COM_EXAMPLE_UI_LAYOUT_LAYOUTSSIZED_HPP
