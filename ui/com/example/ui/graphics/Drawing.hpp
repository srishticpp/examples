// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the component that draws every canvas operation, panel by panel
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_DRAWING_HPP
#define COM_EXAMPLE_UI_GRAPHICS_DRAWING_HPP

#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/** @brief A component that draws each thing a canvas can do, one panel per operation. It holds no state. */
class Drawing final : public Component {
public:
   Drawing() = default;

   Drawing(snull);

   ~Drawing() override = default;

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   /** @brief Rectangles, rounded rectangles, and what opacity does to them. */
   void shapes(Canvas& canvas, Point at);

   /** @brief Lines, and the ends and corners a stroke can have. */
   void strokes(Canvas& canvas, Point at);

   /** @brief One path, filled and stroked, and a curve beside it. */
   void paths(Canvas& canvas, Point at);

   /** @brief The shapes a path builder makes without any maths in the caller. */
   void builders(Canvas& canvas, Point at);

   /** @brief Dash patterns, which any shape can be stroked with. */
   void dashes(Canvas& canvas, Point at);

   /** @brief The two gradients a brush can carry. */
   void gradients(Canvas& canvas, Point at);

   /** @brief What a clip does, and that restore takes it away again. */
   void clipping(Canvas& canvas, Point at);

   /**
    * @brief A clip that is not a rectangle: any path, either fill rule, nested.
    *
    * @details A clip is state, so what is being masked never has to know it is
    * being masked -- the stripes below are the same stripes in all three, and
    * only the clip in force when they were drawn differs.
    */
   void pathClipping(Canvas& canvas, Point at);

   /** @brief The same rows of colour whatever is masking them. */
   void stripes(Canvas& canvas, Rectangle box);

   /** @brief Translation, rotation and scale, each on its own copy. */
   void transforms(Canvas& canvas, Point at);

   /** @brief Text, which a canvas draws from a shaped layout rather than a string. */
   void writing(Canvas& canvas, Point at);

private:
   /** @brief The ink each panel uses, so the whole drawing reads as one thing. */
   static Color ink();

   static Color accent();

   static Color warm();

   /** @brief A five-pointed star, which is the path worth drawing twice. */
   static Path star(Point centre, sdouble outer, sdouble inner);

   /** @brief The heading over each panel, drawn with the canvas rather than a label. */
   static void caption(Canvas& canvas, Point at, const String& text);
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_DRAWING_HPP
