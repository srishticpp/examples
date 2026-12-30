/*
 * The checkered ground a transparent picture is shown over.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_CHECKERBOARD_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_CHECKERBOARD_HPP

#include "com/example/svgplayground/Sizing.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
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
 * @brief The checkered ground under a picture, so that what the picture leaves
 *        transparent -- a mask's fade, a group's opacity -- shows as such.
 *
 * @details It squares only the rectangle the picture lands in, found as the
 * pane's view finds it (`Placement::place`), so it marks the document's own
 * transparency and never frames it; what lies outside the picture is the
 * pane's plain surface. The squares are a fixed size whatever the zoom, and
 * start at the picture's corner, so both panes show the same pattern behind
 * the same point of the document. It takes no input. Copies share one ground.
 * It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<Stack> layers = SafePointer<Stack>::create();
 *   layers->addChild(SafePointer<Component>(SafePointer<Checkerboard>::create(document.size(), Sizing::FIT)));
 *   layers->addChild(SafePointer<Component>(SafePointer<SvgView>::create(document)));
 *   // squares behind the picture alone, showing through where it is transparent
 * @endcode
 *
 * @since SCPP1.0
 */
class Checkerboard final : public Component {
public:

   /**
    * @brief Creates the ground for a picture of @p content size placed by @p sizing.
    * @param content The picture's own size.
    * @param sizing How the pane places it.
    * @par Usage
    * @code
    *   SafePointer<Checkerboard>::create(Size(120.0_sd, 80.0_sd), Sizing::ZOOM);   // squares the whole stage
    * @endcode
    */
   Checkerboard(Size content, Sizing sizing);

   /**
    * @brief Creates the null-state ground.
    * @param value The null marker.
    */
   Checkerboard(snull value);

   /// Destroys the ground.
   ~Checkerboard() override;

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
    * @brief Returns whether this is the null-state ground.
    * @return `true` for the ground made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      Size   dContent;
      Sizing dSizing = Sizing::FIT;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::svgplayground

#endif
