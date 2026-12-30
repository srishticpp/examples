// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Box: the outlined, fixed-size frame DesktopGapsPlayground's "Fit and truncation" tab shows labels and pictures in.
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_BOX_HPP
#define COM_EXAMPLE_UI_WINDOWS_BOX_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief An outlined box of a fixed size around one child, which is given the room inside and no more.
 * @details What the "Fit and truncation" tab shows its labels and pictures in: the child is measured against the
 * box's inside, so a label too long for it must end in an ellipsis and a fitted picture must scale down. Given no
 * height, the box is as tall as its child at the box's width, which is what a wrapped label needs.
 */
class Box final : public Container {
public:

   /**
    * @brief A box of @p width by @p height around @p content.
    *
    * @param content the one child
    * @param width the box's width
    * @param height the box's height, or 0 to be as tall as the child at that width
    * @param fill whether the child is given the whole width inside rather than only what it asks for
    */
   Box(SafePointer<Component> content, sdouble width, sdouble height, sbool fill = false);

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

   void onPaint(Canvas& canvas) override;

private:
   static constexpr sdouble PADDING = 6.0_sd;

   struct Data {
      SafePointer<Component> dContent{ null };
      sdouble                dWidth  = 0.0_sd;
      sdouble                dHeight = 0.0_sd;
      /// The child is given the whole width inside rather than only what it asks for.
      sbool                  dFill = false;
   };

   SafePointer<Data> mData;

   Constraints inside() const;

   void attach();
};
} // namespace com::example::ui::windows

#endif // COM_EXAMPLE_UI_WINDOWS_BOX_HPP
