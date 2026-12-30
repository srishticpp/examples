// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: a component that draws one image straight onto its canvas at three opacities.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_PAINTED_HPP
#define COM_EXAMPLE_UI_GRAPHICS_PAINTED_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/**
 * @brief The same picture drawn straight onto a canvas, three times over.
 *
 * Shows that opacity belongs to the drawing call, not to the image: the same
 * pixels are drawn at a third, two thirds and full opacity.
 */
class Painted final : public Component {
public:

   /**
    * @brief A component that paints @p image.
    * @param image the picture to draw
    */
   explicit Painted(Image image);

   /// @brief The null-state component.
   Painted(snull);

   ~Painted() override = default;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   struct Data {
      Image dImage;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_PAINTED_HPP
