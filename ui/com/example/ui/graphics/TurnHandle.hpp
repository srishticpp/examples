// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the scene item ScenePlayground uses to show an item taking the pointer itself.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_TURNHANDLE_HPP
#define COM_EXAMPLE_UI_GRAPHICS_TURNHANDLE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::layout;
using namespace com::srishticpp::ui::scene;
/// @endcond

/**
 * @brief A round handle that takes the pointer itself: dragging it turns the item it stands on.
 *
 * @details What `GraphicsItem::onPointer()` is for. The view neither selects nor moves while the handle holds
 * the press, and the handle is given every move of it even after the pointer leaves the handle.
 */
class TurnHandle final : public GraphicsItem {
public:
   TurnHandle();

   Rectangle boundingRect() const override;

   sbool contains(Point point) const override;

protected:
   void paint(Canvas& canvas) override;

   sbool onPointer(EventType type, Point point, const PointerEvent&) override;

private:
   struct Data {
      // Where the turn began: the pointer's angle about the pivot, and the table's rotation then.
      sdouble dStartAngle    = 0.0_sd;
      sdouble dStartRotation = 0.0_sd;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_TURNHANDLE_HPP
