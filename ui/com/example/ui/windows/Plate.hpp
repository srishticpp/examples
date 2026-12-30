// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Plate: the rounded, fixed-size ground DesktopGapsPlayground lays its effect cards and cursor area on.
#pragma once

#ifndef COM_EXAMPLE_UI_WINDOWS_PLATE_HPP
#define COM_EXAMPLE_UI_WINDOWS_PLATE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::windows {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/** @brief A rounded plate of a fixed size: the ground of a card, and what gives a Stack its size. */
class Plate final : public Component {
public:

   /**
    * @brief A plate that measures @p width by @p height.
    *
    * @param width the width it asks for
    * @param height the height it asks for
    * @param filled whether it fills its inside with the raised surface or only draws its outline
    */
   Plate(sdouble width, sdouble height, sbool filled);

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      sdouble dWidth  = 0.0_sd;
      sdouble dHeight = 0.0_sd;
      sbool   dFilled = true;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::windows

#endif // COM_EXAMPLE_UI_WINDOWS_PLATE_HPP
