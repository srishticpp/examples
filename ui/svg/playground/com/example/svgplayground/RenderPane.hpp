/*
 * One of the two panes: a caption over a picture on a checkered ground.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_SVGPLAYGROUND_RENDERPANE_HPP
#define COM_EXAMPLE_SVGPLAYGROUND_RENDERPANE_HPP

#include "com/example/svgplayground/Sizing.hpp"
#include "com/srishticpp/lang/Function.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/Component.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/control/ScrollView.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"

namespace com::example::svgplayground {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Component;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::control::ScrollView;
using com::srishticpp::ui::geometry::Size;
/// @endcond

/**
 * @brief One of the playground's two panes: a caption over a picture, laid on
 *        a checkered ground, with its bounds outlined on request.
 *
 * @details The pane does not know what the picture is; the vector pane holds
 * an `SvgView` and the bitmap pane an `ImageView`, and each tells its view how
 * to place the document through the function it was made with. Under
 * `Sizing::ZOOM` the picture moves onto a stage the document's size times the
 * zoom, inside a scroll view; under the other sizings it fills the pane.
 *
 * The pane is a component: whatever holds it -- the window it is laid out in
 * -- keeps its state alive, and the listeners inside it reach that state
 * weakly, so nothing it holds holds it back. It is a UI-thread object, as
 * every component is.
 *
 * @par Usage
 * @code
 *   SafePointer<SvgView> vectors = SafePointer<SvgView>::create(document);
 *   SafePointer<RenderPane> pane = SafePointer<RenderPane>::create(
 *      "Vectors"_s, SafePointer<Component>(vectors), document.size(),
 *      Function<void(Sizing)>([vectors](Sizing sizing) mutable {
 *      vectors->setScaleMode(sizing == Sizing::FIT ? SvgView::ScaleMode::FIT : SvgView::ScaleMode::STRETCH);
 *   }));
 *   row->addChild(SafePointer<Component>(pane));
 *   pane->setZoom(4.0_sd);
 *   pane->setSizing(Sizing::ZOOM);   // four times the document's size, in a scroll view
 * @endcode
 *
 * @since SCPP1.0
 */
class RenderPane final : public Container {
public:

   /**
    * @brief Creates a pane, placing its picture under `Sizing::FIT`.
    * @param caption What the pane shows, above it.
    * @param picture The view that draws the document.
    * @param content The document's own size.
    * @param applySizing Tells @p picture how to place the document under a
    *        sizing; called once now, and on every `setSizing()`.
    * @par Usage
    * @code
    *   SafePointer<RenderPane>::create("Bitmap"_s, SafePointer<Component>(bitmap), document.size(), placeBitmap);
    * @endcode
    */
   RenderPane(String caption, SafePointer<Component> picture, Size content, Function<void(Sizing)> applySizing);

   /**
    * @brief Creates the null-state pane.
    * @param value The null marker.
    */
   RenderPane(snull value);

   /// Releases this handle on the pane.
   ~RenderPane() override;


   /**
    * @brief Returns the scroll view the pane scrolls through under `Sizing::ZOOM`.
    * @return The scroll view; it is shown only under that sizing.
    * @par Usage
    * @code
    *   pane->scrollView()->scrollTo(40.0_sd, 0.0_sd);   // pans, once the pane is zoomed
    * @endcode
    */
   SafePointer<ScrollView> scrollView() const;

   /**
    * @brief Places the picture under @p value.
    * @param value The sizing; `ZOOM` moves the picture into the scroll view,
    *        and the others put it back in the pane.
    */
   void setSizing(Sizing value);

   /**
    * @brief Sets the magnification `Sizing::ZOOM` shows.
    * @param value The zoom; 1 is the document's own size.
    */
   void setZoom(sdouble value);

   /**
    * @brief Sets the document's own size.
    * @param value The size the zoom multiplies and the outline places.
    */
   void setContentSize(Size value);

   /**
    * @brief Sets the caption.
    * @param value The text above the picture.
    */
   void setCaption(String value);

   /**
    * @brief Shows or hides the outline of where the picture lands.
    * @param value Whether it is drawn.
    */
   void setShowBounds(sbool value);


   /**
    * @brief Returns whether this is the null-state pane.
    * @return `true` for the pane made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the column in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::svgplayground

#endif
