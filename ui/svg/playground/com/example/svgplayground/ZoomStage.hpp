/*
 * A box the document's own size times the zoom, for a scroll view to hold.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_ZOOMSTAGE_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_ZOOMSTAGE_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief A box exactly the document's own size times the zoom, holding the
 *        pane's picture, for a scroll view to scroll.
 *
 * @details A scroll view lets its content be as large as it asks; this asks
 * for the zoomed size and lays its one child over all of it. Both panes give
 * theirs the same zoom, so the vectors and the bitmap are shown at exactly the
 * same magnification. Copies share one stage. It is a UI-thread object, as
 * every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<ZoomStage> stage = SafePointer<ZoomStage>::create(Size(120.0_sd, 80.0_sd), 3.0_sd);
 *   stage->setContent(picture);
 *   SafePointer<ScrollView> scroll = SafePointer<ScrollView>::create(SafePointer<Component>(stage));
 *   stage->zoomedSize();   // Size[width=360.0, height=240.0]
 * @endcode
 *
 * @since SCPP1.0
 */
class ZoomStage final : public Container {
public:

   /**
    * @brief Creates an empty stage for a picture of @p content size at @p zoom.
    * @param content The document's own size, in logical pixels.
    * @param zoom The magnification; 1 is the document's own size.
    * @par Usage
    * @code
    *   SafePointer<ZoomStage>::create(document.size(), 2.0_sd)->zoomedSize();   // twice the document
    * @endcode
    */
   ZoomStage(Size content, sdouble zoom);

   /**
    * @brief Creates the null-state stage.
    * @param value The null marker.
    */
   ZoomStage(snull value);

   /// Destroys the stage.
   ~ZoomStage() override;

   /**
    * @brief Puts @p value on the stage, in place of whatever was there.
    * @param value The picture; it must have no other parent.
    */
   void setContent(SafePointer<Component> value);

   /**
    * @brief Takes the picture off the stage, so another parent may hold it.
    * @par Usage
    * @code
    *   stage->releaseContent();
    *   host->addChild(picture);   // the picture now lies in the pane itself
    * @endcode
    */
   void releaseContent();

   /**
    * @brief Sets the magnification, and lays the stage out again.
    * @param value The zoom; 1 is the document's own size.
    */
   void setZoom(sdouble value);

   /**
    * @brief Sets the document's own size, and lays the stage out again.
    * @param value The size the zoom multiplies.
    */
   void setContentSize(Size value);

   /**
    * @brief Returns the stage's size at the current zoom.
    * @return The document's own size times the zoom.
    */
   Size zoomedSize() const;

   /**
    * @brief Returns whether this is the null-state stage.
    * @return `true` for the stage made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data {
      Size    dContentSize;
      sdouble dZoom = 1.0_sd;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::svgplayground

#endif
