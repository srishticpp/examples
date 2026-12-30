/*
 * The outline of where a pane's picture lands, drawn over it.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_BOUNDSOVERLAY_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_BOUNDSOVERLAY_HPP

#include "com/example/svgplayground/Sizing.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Point.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Point;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::graphics::Canvas;
/// @endcond

/**
 * @brief Outlines where a pane's picture lands -- dashed in the accent -- and
 *        the box it is placed in, over the picture itself.
 *
 * @details It takes no input: a click or a wheel turn passes through it to
 * whatever lies under it, so the pane still scrolls. Hidden, which it is until
 * `setShowing(true)`, it draws nothing. Copies share one overlay. It is a
 * UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<BoundsOverlay> outline =
 *      SafePointer<BoundsOverlay>::create(document.size(), Sizing::FIT);
 *   layers->addChild(SafePointer<Component>(outline));   // the top layer
 *   outline->setShowing(true);   // the picture's rectangle, dashed, from the next paint
 *   outline->hitTest(Point(5.0_sd, 5.0_sd)).isNull();   // true: clicks go through
 * @endcode
 *
 * @since SCPP1.0
 */
class BoundsOverlay final : public Component {
public:

   /**
    * @brief Creates a hidden overlay for a picture of @p content size placed by @p sizing.
    * @param content The picture's own size.
    * @param sizing How the pane places it.
    * @par Usage
    * @code
    *   SafePointer<BoundsOverlay>::create(Size(120.0_sd, 80.0_sd), Sizing::ZOOM);
    * @endcode
    */
   BoundsOverlay(Size content, Sizing sizing);

   /**
    * @brief Creates the null-state overlay.
    * @param value The null marker.
    */
   BoundsOverlay(snull value);

   /// Destroys the overlay.
   ~BoundsOverlay() override;

   /**
    * @brief Sets how the pane places the picture, and redraws.
    * @param value The pane's sizing.
    */
   void setSizing(Sizing value);

   /**
    * @brief Sets the picture's own size, and redraws.
    * @param value The size of the document the pane shows.
    */
   void setContentSize(Size value);

   /**
    * @brief Shows or hides the outlines.
    * @param value Whether they are drawn.
    */
   void setShowing(sbool value);

   /**
    * @brief Answers nothing: the overlay is never what a click lands on.
    * @param localPoint The point asked about, unused.
    * @return The null-state handle, always, so the event reaches what is under it.
    * @par Usage
    * @code
    *   overlay->hitTest(Point(0.0_sd, 0.0_sd)).isNull();   // true
    * @endcode
    */
   SafePointer<Component> hitTest(Point localPoint) override;

   /**
    * @brief Returns whether this is the null-state overlay.
    * @return `true` for the overlay made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      Size   dContent;
      Sizing dSizing  = Sizing::FIT;
      sbool  dShowing = false;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::svgplayground

#endif
