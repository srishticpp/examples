/*
 * The Rich Text Editor's outline as a drawer over the document on a narrow window.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_RICHTEXTEDITOR_OUTLINEDRAWER_HPP
#define COM_EXAMPLE_RICHTEXTEDITOR_OUTLINEDRAWER_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Container.hpp"
#include "com/srishticpp/ui/geometry/Constraints.hpp"
#include "com/srishticpp/ui/geometry/Rectangle.hpp"
#include "com/srishticpp/ui/geometry/Size.hpp"
#include "com/srishticpp/ui/graphics/Canvas.hpp"

namespace com::example::richtexteditor {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::Container;
using com::srishticpp::ui::geometry::Constraints;
using com::srishticpp::ui::geometry::Rectangle;
using com::srishticpp::ui::geometry::Size;
using com::srishticpp::ui::graphics::Canvas;
/// @endcond

/**
 * @brief The editor's outline as a drawer over the document on a narrow window.
 *
 * @details A panel's width, or most of a narrow window's, and the height it is given, on the window's ground so
 * the document under it does not show through; its child fills it. Holds no state of its own.
 *
 * @par Usage
 * @code
 *   SafePointer<OutlineDrawer> drawer = SafePointer<OutlineDrawer>::create();
 *   drawer->addChild(SafePointer<Component>(outline));
 * @endcode
 *
 * @since SCPP1.0
 */
class OutlineDrawer final : public Container {
public:
   /// An empty drawer.
   OutlineDrawer();

   ~OutlineDrawer() override;

protected:
   /// A panel's width, or most of a narrow window's, and all the height offered.
   Size onMeasure(Constraints constraints) override;

   /// The child over the whole drawer.
   void onArrange(Rectangle localBounds) override;

   /// The window's ground and a border, under the child.
   void onPaint(Canvas& canvas) override;
};
} // namespace com::example::richtexteditor

#endif // COM_EXAMPLE_RICHTEXTEDITOR_OUTLINEDRAWER_HPP
