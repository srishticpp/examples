/*
 * The marks under the zoom slider, and the doubling scale it moves along.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_ZOOMSCALE_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_ZOOMSCALE_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::graphics::Canvas;
/// @endcond

/**
 * @brief The marks under the zoom slider -- 25, 100, 200, 400 and 800 per
 *        cent -- and the doubling scale the slider moves along.
 *
 * @details A zoom is felt in doublings, so the slider runs over the zoom's
 * base-2 logarithm, from 2^-2 (25%) to 2^3 (800%): each doubling is the same
 * distance along it, and 100% sits two fifths of the way. Each mark is
 * centred where the slider's thumb centres at that zoom, by the slider's own
 * arithmetic over the theme's thumb size, and the end marks are kept inside
 * the scale. It holds no state and takes no input; it is a UI-thread object,
 * as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<Slider> zoom = SafePointer<Slider>::create(ZoomScale::LEAST, ZoomScale::MOST,
 *                                                          ZoomScale::positionOf(3.0_sd));
 *   column->addChild(SafePointer<Component>(zoom));
 *   column->addChild(SafePointer<Component>(SafePointer<ZoomScale>::create()));   // aligned under it
 *   ZoomScale::zoomAt(zoom->value());   // 3.0
 * @endcode
 *
 * @since SCPP1.0
 */
class ZoomScale final : public Component {
public:
   /// The slider's least position: 2^-2, a quarter of the document's size.
   static const sdouble LEAST;

   /// The slider's greatest position: 2^3, eight times the document's size.
   static const sdouble MOST;

   /**
    * @brief Returns the slider position for @p zoom.
    * @param zoom The zoom; 1 is the document's own size.
    * @return Its base-2 logarithm, kept within `LEAST` and `MOST`.
    * @par Usage
    * @code
    *   ZoomScale::positionOf(4.0_sd);   // 2.0
    * @endcode
    */
   static sdouble positionOf(sdouble zoom);

   /**
    * @brief Returns the zoom at slider position @p position.
    * @param position A position between `LEAST` and `MOST`.
    * @return Two to the power of @p position.
    * @par Usage
    * @code
    *   ZoomScale::zoomAt(-1.0_sd);   // 0.5
    * @endcode
    */
   static sdouble zoomAt(sdouble position);

   /**
    * @brief Returns the zooms the scale marks.
    * @return 0.25, 1, 2, 4 and 8, left to right.
    * @par Usage
    * @code
    *   ZoomScale::marks().length();   // 5
    *   ZoomScale::marks()[1_si];      // 1.0, the document's own size
    * @endcode
    */
   static Array<sdouble> marks();

   /// Creates the scale.
   ZoomScale() = default;

   /**
    * @brief Creates the null-state scale.
    * @param value The null marker.
    */
   ZoomScale(snull value);

   /// Destroys the scale.
   ~ZoomScale() override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;
};
} // namespace com::example::svgplayground

#endif
