// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// DragChip: the chip on DesktopGapsPlayground's Integration tab whose drag carries a picture of itself.
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_DRAGCHIP_HPP
#define COM_EXAMPLE_UI_WINDOWS_DRAGCHIP_HPP

#include "com/srishticpp/lang/WeakPointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief A chip that starts a drag carrying a picture of itself: pressed, it captures the pointer and drives the
 * session as the pointer moves, dropping where it is released.
 */
class DragChip final : public Component {
public:

   /**
    * @brief A chip that reports where its drags were dropped in @p shell's status bar.
    *
    * @param shell the window whose content the drop is aimed into; held weakly
    */
   explicit DragChip(SafePointer<SrishtiWindow> shell);

protected:
   Size onMeasure(Constraints constraints) override;

   /// The pointer's press, moves and release drive the drag.
   void onEvent(SafePointer<Event> event) override;

   void onPaint(Canvas& canvas) override;

private:
   /// The chip as a picture: the plate it paints -- the accent, rounded as onPaint rounds it -- at one pixel a point,
   /// clear outside the corners so only the chip floats under the pointer.
   static Image picture();

   SafePointer<Component> under(Point windowPoint) const;

   void pressed(SafePointer<Event> event);

   void moved(SafePointer<Event> event);

   void released(SafePointer<Event> event);

   struct Data {
      WeakPointer<SrishtiWindow> dShell;
      DragSession                dSession{ null };
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::windows

#endif // COM_EXAMPLE_UI_WINDOWS_DRAGCHIP_HPP
