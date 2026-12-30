/*
 * The zoom, sizing, bitmap resolution and bounds controls under the panes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_RENDERINGCONTROLS_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_RENDERINGCONTROLS_HPP

#include "com/example/svgplayground/Sizing.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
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
 * @brief The controls under the two panes: zoom, sizing, the bitmap's
 *        resolution, and the bounds outline.
 *
 * @details Each control reports through the function set for it, and nothing
 * else: the window decides what a change does to the panes. Moving the zoom
 * slider selects `Sizing::ZOOM`, since the zoom is what that sizing shows. The
 * resolutions offered are the document's own size times each of
 * `resolutions()`.
 *
 * The controls are a component, a card titled "Rendering controls": whatever
 * holds them keeps their state alive, and the listeners inside reach it
 * weakly. It is a UI-thread object, as every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<RenderingControls> controls = SafePointer<RenderingControls>::create(document.size(), 3.0_sd);
 *   controls->onZoom(Function<void(sdouble)>([pane](sdouble zoom) mutable {
 *      pane->setZoom(zoom);   // 2.0 when the slider reads 200%
 *   }));
 *   body->addChild(SafePointer<Component>(controls));
 * @endcode
 *
 * @since SCPP1.0
 */
class RenderingControls final : public Container {
public:

   /**
    * @brief Returns the bitmap resolutions offered, as multiples of the document's own size.
    * @return 1, 2, 4 and 8, in the order the list shows them.
    * @par Usage
    * @code
    *   RenderingControls::resolutions()[2_si];   // 4.0
    * @endcode
    */
   static Array<sdouble> resolutions();

   /**
    * @brief Creates the controls for a document of @p content size.
    * @param content The document's own size, which the resolution choices name.
    * @param zoom The zoom the slider starts at; 1 is the document's own size,
    *        and the slider runs from 0.25 to 8.
    * @par Usage
    * @code
    *   SafePointer<RenderingControls>::create(Size(120.0_sd, 80.0_sd), 2.0_sd);   // the slider reads 200%
    * @endcode
    */
   RenderingControls(Size content, sdouble zoom);

   /**
    * @brief Creates the null-state controls.
    * @param value The null marker.
    */
   RenderingControls(snull value);

   /// Releases this handle on the controls.
   ~RenderingControls() override;


   /**
    * @brief Names the resolution choices for a document of @p value size,
    *        keeping the multiple chosen.
    * @param value The size of the document now shown.
    * @par Usage
    * @code
    *   controls->setContentSize(Size(240.0_sd, 160.0_sd));   // "2x . 480 x 320", and so on
    * @endcode
    */
   void setContentSize(Size value);

   /**
    * @brief Selects the resolution @p multiple, as though it were picked.
    * @param multiple One of `resolutions()`; any other is ignored.
    * @par Usage
    * @code
    *   controls->selectResolution(1.0_sd);   // back to 1x, after a larger one was refused
    * @endcode
    */
   void selectResolution(sdouble multiple);

   /**
    * @brief Returns the bitmap resolution chosen, as a multiple of the document's own size.
    * @return One of `resolutions()`.
    */
   sdouble resolution() const;

   /**
    * @brief Sets what a move of the zoom slider does.
    * @param listener Told the new zoom; 1 is the document's own size.
    * @par Usage
    * @code
    *   controls->onZoom(Function<void(sdouble)>([pane](sdouble zoom) mutable { pane->setZoom(zoom); }));
    * @endcode
    */
   void onZoom(Function<void(sdouble)> listener);

   /**
    * @brief Sets what a change of sizing does.
    * @param listener Told the sizing chosen.
    * @par Usage
    * @code
    *   controls->onSizing(Function<void(Sizing)>([pane](Sizing sizing) mutable { pane->setSizing(sizing); }));
    * @endcode
    */
   void onSizing(Function<void(Sizing)> listener);

   /**
    * @brief Sets what a change of bitmap resolution does.
    * @param listener Told the multiple of the document's own size chosen.
    * @par Usage
    * @code
    *   controls->onResolution(Function<void(sdouble)>([document, bitmap](sdouble multiple) mutable {
    *      bitmap->setImage(SvgRenderer::rasterize(document, document.size(), multiple));
    *   }));
    * @endcode
    */
   void onResolution(Function<void(sdouble)> listener);

   /**
    * @brief Sets what the bounds checkbox does.
    * @param listener Told whether the box is now checked.
    * @par Usage
    * @code
    *   controls->onShowBounds(Function<void(sbool)>([pane](sbool on) mutable { pane->setShowBounds(on); }));
    * @endcode
    */
   void onShowBounds(Function<void(sbool)> listener);


   /**
    * @brief Returns whether these are the null-state controls.
    * @return `true` for the controls made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the card in place as this one's child, once a handle owns it.
   void attach();

   /// Shows the zoom's state and tells the window of a new sizing, once.
   static void report(SafePointer<Data> data);
};
} // namespace com::example::svgplayground

#endif
