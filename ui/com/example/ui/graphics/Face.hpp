// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: a round, labelled disc ScenePlayground shows in its shaped and click-through windows.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_FACE_HPP
#define COM_EXAMPLE_UI_GRAPHICS_FACE_HPP

#include "com/example/ui/graphics/FontSample.hpp"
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

/** @brief A round face: a filled disc with a rim and a label, drawn on a clear background. */
class Face final : public Component {
public:
   explicit Face(String words);

protected:
   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      // Set once when the face is made.
      String dWords;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_FACE_HPP
