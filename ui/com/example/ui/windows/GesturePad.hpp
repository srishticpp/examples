// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// GesturePad: the square on DesktopFeaturesDemo's Gestures tab that a pinch zooms, a rotation turns and a two-finger
// drag moves, with the last gesture written under it.
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_GESTUREPAD_HPP
#define COM_EXAMPLE_UI_WINDOWS_GESTUREPAD_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief A square that a gesture zooms, turns and moves, with the last gesture written under it.
 */
class GesturePad final : public Component {
public:
   /** @brief A pad with the square at rest in its middle. */
   GesturePad();

   /** @brief Applies one gesture's change and says what it was. */
   void apply(const GestureEvent& gesture);

   /** @brief Puts the square back as it started. */
   void reset();

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      sdouble dZoom     = 1.0_sd;
      sdouble dAngle    = 0.0_sd;
      Point   dOffset   = Point();
      sint    dGestures = 0_si;
      String  dLast     = "Pinch, turn or drag two fingers here"_s;
   };

   SafePointer<Data> mData;

   static String phaseName(GesturePhase phase);

   static String deviceName(PointerDeviceType device);
};
} // namespace com::example::ui::windows

#endif // COM_EXAMPLE_UI_WINDOWS_GESTUREPAD_HPP
