// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Stage: the animation playground's preview geometry, its colours and the outlines of the shapes it moves.
#pragma once

#ifndef COM_EXAMPLE_UI_ANIMATION_STAGE_HPP
#define COM_EXAMPLE_UI_ANIMATION_STAGE_HPP

#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
using namespace com::srishticpp::ui::theme;

class Subject;
/// @endcond

/**
 * @brief Where things sit in the animation playground's preview, and how they are drawn: the measures, colours,
 *        motions and shape outlines that Preview paints with and AnimationDemo builds its runs from.
 */
class Stage final {
public:
   /// The preview's size.
   static constexpr sdouble PREVIEW_WIDTH  = 760.0_sd;
   static constexpr sdouble PREVIEW_HEIGHT = 220.0_sd;
   /// The subject's size before the size slider changes it.
   static constexpr sdouble BOX = 56.0_sd;

   /**
    * @brief The track the subject travels: inset from the preview's edges, with room past its right
    *        end for an overshoot of HEADROOM -- the Spring tab's sliders are bounded so its curve
    *        peaks within it, and anything further is drawn at the preview's edge.
    */
   static constexpr sdouble HEADROOM    = 0.32_sd;
   static constexpr sdouble TRACK_LEFT  = 40.0_sd;
   static constexpr sdouble TRACK_RIGHT = TRACK_LEFT +
                                          (PREVIEW_WIDTH - 2.0_sd * TRACK_LEFT - BOX) / (1.0_sd + HEADROOM);
   /// High enough that Properties' square, at its spring-swollen largest and half turned, stays inside.
   static constexpr sdouble TRACK_Y = PREVIEW_HEIGHT * 0.55_sd;
   /** @brief A frame later than this after the one before counts as late: two refreshes. */
   static constexpr sdouble LATE_MILLIS = 34.0_sd;
   /// The index of the ring among the shape names: the one shape that is stroked rather than filled.
   static constexpr sint RING = 6_si;

   /** @brief The playground's blue. */
   static Color accent();

   /** @brief The playground's orange. */
   static Color warm();

   /** @brief The theme's own colours, so the preview reads in a dark theme as well as a light one. */
   static Color themed(ThemeColorToken token);

   /** @brief The colour of the preview's gridlines and guides. */
   static Color grid();

   /** @brief The colour the colour box's entry @p index names; the first for an index out of range. */
   static Color colourAt(sint index);

   /** @brief A cubic Bezier point by de Casteljau: blends of blends three levels deep, each an Interpolators::lerp. */
   static Point bezierAt(Point p0, Point p1, Point p2, Point p3, sdouble t);

   /** @brief The middle of the preview, where the turn, the pulse and the circle sit. */
   static Point middle();

   /** @brief The Bezier motion's control points, shared by the subject and the guide drawn under it. */
   static Array<Point> bezierMotion();

   /**
    * @brief Where the subject's centre is for its motion and progress. Progress past one -- a
    *        spring's overshoot -- carries on along the motion, except along the Bezier, which ends
    *        where its curve does, and the bounce, which comes back off its floor.
    */
   static Point motionCentre(const Subject& s);

   /** @brief The outline of a shape of the given size, centred on nought; a ring is stroked, not filled. */
   static Path shapePath(sint shape, sdouble size);
};
} // namespace com::example::ui::animation

#endif // COM_EXAMPLE_UI_ANIMATION_STAGE_HPP
