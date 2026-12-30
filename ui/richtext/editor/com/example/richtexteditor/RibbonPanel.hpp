/*
 * A ribbon tab's page: its controls on a bordered panel under the tab strip, as tall as its peers.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_RIBBONPANEL_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_RIBBONPANEL_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief A ribbon tab's page: its controls on a bordered, rounded panel set a
 *        little below the tab strip, so the strip and the page read as one tab.
 *
 * @details The panels of one ribbon are made peers with `matchHeightOf()`:
 * each is then as tall as the tallest of them, as last measured, so switching
 * tabs does not move the document below. A UI-thread object, as every
 * component is.
 *
 * @par Usage
 * @code
 *   SafePointer<RibbonPanel> home = SafePointer<RibbonPanel>::create(SafePointer<Component>(ribbon));
 *   SafePointer<RibbonPanel> view = SafePointer<RibbonPanel>::create(SafePointer<Component>(viewRow));
 *   home->matchHeightOf(view);
 *   view->matchHeightOf(home);
 * @endcode
 *
 * @since SCPP1.0
 */
class RibbonPanel final : public Container {
public:

   /**
    * @brief Puts @p content on a panel.
    * @param content The tab's controls.
    * @par Usage
    * @code
    *   SafePointer<RibbonPanel>::create(SafePointer<Component>(ribbon));
    * @endcode
    */
   explicit RibbonPanel(SafePointer<Component> content);

   /**
    * @brief Creates the null-state panel.
    * @param value The null marker.
    */
   RibbonPanel(snull value);

   /// Destroys the panel.
   ~RibbonPanel() override;

   /**
    * @brief Makes this panel at least as tall as @p peer was when last measured.
    * @param peer Another tab's panel; held weakly.
    * @par Usage
    * @code
    *   view->matchHeightOf(home);
    * @endcode
    */
   void matchHeightOf(SafePointer<RibbonPanel> peer);

   /**
    * @brief Keeps this panel to a share of a view @p height tall, its controls scrolling inside it.
    *
    * A phone with its keyboard up leaves the document a few lines under a
    * full ribbon; held to under a third of the view, and never below 64
    * units, the panel leaves the document the rest. A desktop window is tall
    * enough that the share never binds. Until a height is given, or after a
    * negative one, the panel is as tall as its controls.
    *
    * @param height The height of the view the panel sits in; negative for no limit.
    * @par Usage
    * @code
    *   home->fitWithin(640.0_sd);   // at most 192 tall
    * @endcode
    */
   void fitWithin(sdouble height);

   /**
    * @brief Returns whether this is the null-state panel.
    * @return `true` for the panel made with `null`.
    */
   sbool isNull() const override;

protected:
   Size onMeasure(Constraints constraints) override;

   void onArrange(Rectangle localBounds) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data;
   SafePointer<Data> mData;

   /// Puts the content in place as this one's child, once a handle owns it.
   void attach();
};
} // namespace com::example::richtexteditor

#endif
