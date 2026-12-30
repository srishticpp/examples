/*
 * Holds one view and records how long its last paint took.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_PAINTCLOCK_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_PAINTCLOCK_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::graphics::Canvas;
/// @endcond

/**
 * @brief Holds one view, laid over all of it, and records how long the
 *        view's last paint took.
 *
 * @details The time is the view's own paint, read with `System::nanoTime()`
 * around it, and only recorded: the clock never changes what is shown, since
 * anything it changed on a paint would ask for another paint, and the window
 * would never rest. Whoever wants the figure asks `lastPaintNanos()`. It is a
 * UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<PaintClock> clock = SafePointer<PaintClock>::create(SafePointer<Component>(vectors));
 *   pane->addChild(SafePointer<Component>(clock));
 *   clock->lastPaintNanos();   // 0 until it is first painted, then the last paint's time
 * @endcode
 *
 * @since SCPP1.0
 */
class PaintClock final : public Container {
public:

   /**
    * @brief Creates a clock around @p view.
    * @param view The view timed; it fills the clock.
    * @par Usage
    * @code
    *   SafePointer<PaintClock>::create(SafePointer<Component>(bitmap));
    * @endcode
    */
   explicit PaintClock(SafePointer<Component> view);

   /**
    * @brief Creates the null-state clock.
    * @param value The null marker.
    */
   PaintClock(snull value);

   /// Destroys the clock.
   ~PaintClock() override;

   /**
    * @brief Returns how long the view's last paint took.
    * @return Nanoseconds; 0 before the first paint.
    */
   slong lastPaintNanos() const;

   /**
    * @brief Returns whether this is the null-state clock.
    * @return `true` for the clock made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      SafePointer<Component> dView;
      slong                  dLast = 0_sl;
   };
   SafePointer<Data> mData;

   /// Puts the view in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::svgplayground

#endif
