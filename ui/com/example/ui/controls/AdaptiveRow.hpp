/*
 * A row that stacks its children into a column when it is too narrow for them side by side.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_ADAPTIVEROW_HPP
#define COM_EXAMPLE_UI_CONTROLS_ADAPTIVEROW_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::ui::controls {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief Lays its children side by side when it is at least `narrowest` wide, and one under another when it is not.
 *
 * @details Side by side, a child that does not grow takes its own width, and what is left goes to the children that
 * grow, by their `LayoutParameters::grow()` -- to the last when none does; a child that grows fills the height, the
 * others stand at their own height from the top. Stacked, every child takes the whole width at its own height, except a
 * last child that grows, which takes what is left of the height, so a scroll view of controls under a view scrolls
 * there. Each child's margin is kept in both. A desktop window shows a picture beside its controls; a phone, too
 * narrow for both, shows the controls under the picture, where a scroll view around this can reach them.
 */
class AdaptiveRow final : public Container {
public:

   /**
    * @brief Creates an empty row that stacks below @p narrowest.
    * @param narrowest The least width, in logical pixels, at which the children stand side by side.
    * @param spacing The gap between neighbouring children, across or down.
    * @par Usage
    * @code
    *   SafePointer<AdaptiveRow> pane = SafePointer<AdaptiveRow>::create(640.0_sd, 24.0_sd);
    *   pane->addChild(picture);
    *   pane->addChild(controls);   // beside the picture on a desktop, under it on a phone
    * @endcode
    */
   AdaptiveRow(sdouble narrowest, sdouble spacing);

   /**
    * @brief Creates the null-state row.
    * @param value The null marker.
    */
   AdaptiveRow(snull value);

   /// Destroys the row.
   ~AdaptiveRow() override;

   /**
    * @brief Whether this row is the null-state one.
    * @return `true` for the row made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   /** Whether @p width is too little for the children side by side. */
   sbool stacksAt(sdouble width) const;

   struct Data {
      sdouble dNarrowest = 0.0_sd;
      sdouble dSpacing   = 0.0_sd;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls
#endif
