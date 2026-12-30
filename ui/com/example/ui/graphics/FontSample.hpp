// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: a line of sample text ScenePlayground sets in whichever font its combo box picks.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_FONTSAMPLE_HPP
#define COM_EXAMPLE_UI_GRAPHICS_FONTSAMPLE_HPP

#include "com/example/ui/graphics/ModuleTable.hpp"
#include "com/example/ui/graphics/TurnHandle.hpp"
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

/** @brief A line of sample text in whatever font it is given. */
class FontSample final : public Component {
public:
   FontSample();

   void setFont(Font value);

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   static inline const String SAMPLE = "The quick brown fox jumps over the lazy dog"_s;
   struct Data {
      // The font the sample is set in.
      Font dFont;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_FONTSAMPLE_HPP
