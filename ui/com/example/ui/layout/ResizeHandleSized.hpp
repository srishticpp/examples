// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// A pane whose extent along one axis is whatever it was last told: the thing a
// ResizeHandle moves in the resize-handle example.
#pragma once

#ifndef COM_EXAMPLE_UI_LAYOUT_RESIZEHANDLESIZED_HPP
#define COM_EXAMPLE_UI_LAYOUT_RESIZEHANDLESIZED_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::layout {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using com::srishticpp::ui::layout::Orientation;
/// @endcond

/**
 * @brief A pane whose extent along one axis is whatever it was last told.
 *
 * @details Layouts of your own usually already have one -- a capped form, a
 * fixed console strip, a sidebar -- and a ResizeHandle moves it.
 */
class ResizeHandleSized final : public Container {
public:

   /**
    * @brief Makes a pane around @p content and adds it as the only child.
    *
    * @details A container takes children only once a SafePointer owns it, so
    * the child is added after create().
    *
    * @param content the component the pane holds
    * @param axis the axis along which the extent applies
    * @param extent the starting extent in logical pixels
    * @return the pane, holding @p content
    */
   static SafePointer<ResizeHandleSized> of(SafePointer<Component> content, Orientation axis, sdouble extent);

   /**
    * @brief Makes a pane without adding @p content; use of() instead.
    *
    * @param content the component the pane holds
    * @param axis the axis along which the extent applies
    * @param extent the starting extent in logical pixels
    */
   ResizeHandleSized(SafePointer<Component> content, Orientation axis, sdouble extent);

   /** @brief Makes the null-state pane. */
   ResizeHandleSized(snull value);

   /**
    * @brief Answers the current extent.
    *
    * @return the extent in logical pixels
    */
   sdouble extent() const;

   /**
    * @brief Sets the extent, never below 48 pixels, and asks for a new layout.
    *
    * @param value the new extent in logical pixels
    */
   void setExtent(sdouble value);

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data {
      SafePointer<Component> dContent{ null };
      Orientation            dAxis{ Orientation::VERTICAL };
      sdouble                dExtent{ 0.0_sd };
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::layout

#endif // COM_EXAMPLE_UI_LAYOUT_RESIZEHANDLESIZED_HPP
