// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Preview: the animation playground's drawing area -- gridlines, the motion's guide, the subject and a crowd.
#pragma once

#ifndef COM_EXAMPLE_UI_ANIMATION_PREVIEW_HPP
#define COM_EXAMPLE_UI_ANIMATION_PREVIEW_HPP

#include "com/example/ui/animation/Subject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::graphics;
/// @endcond

/** @brief The preview: gridlines, a dashed track, the subject, and a crowd when the stress test runs. */
class Preview final : public Component {
public:
   /** @brief A preview with its subject at rest at the left of the track. */
   Preview();

   /** @brief The null-state preview. */
   Preview(snull);

   ~Preview() override = default;

   /** @brief What the preview paints about its subject. */
   Subject subject() const;

   /** @brief Replaces the subject and repaints. */
   void setSubject(Subject value);

   /** @brief The crowd's positions; empty when no stress test runs. */
   void setCrowd(DynamicArray<Point> positions);

   /** @brief The path the subject follows, drawn faintly under it; null-state for none. */
   void setPath(Path value);

protected:
   Size onMeasure(Constraints constraints) override;

   void onPaint(Canvas& canvas) override;

private:
   /** @brief The faint guide of the motion: the dashed track across, or the line, circle or curve followed. */
   void paintGuide(Canvas& canvas);

   struct Data {
      Subject             dSubject;
      DynamicArray<Point> dCrowd;
      Path                dPath{ null };
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::animation

#endif // COM_EXAMPLE_UI_ANIMATION_PREVIEW_HPP
