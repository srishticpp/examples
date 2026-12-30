// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// FrameStats: what the animation playground's frames measured -- the interval between them, and how many came late.
#pragma once

#ifndef COM_EXAMPLE_UI_ANIMATION_FRAMESTATS_HPP
#define COM_EXAMPLE_UI_ANIMATION_FRAMESTATS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::ui::animation {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief What the frames measured: the interval between them, and how many came late.
 * @details The Animator keeps no frame statistics, so the run's clock notes each of its own frames here. Copies
 *          share one state, so a frame noted through the playground's getter is the playground's; clone() takes
 *          an independent snapshot, which is how the playground keeps button-driven frames out of the count.
 *          Not synchronized; touched only on the UI thread.
 */
class FrameStats final : public DefaultObject {
public:
   /** @brief Makes the statistics of a run with no frames yet. */
   FrameStats();

   /** @brief Makes the null-state statistics. */
   FrameStats(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~FrameStats() override;

   /** @brief Whether this is the null-state statistics. */
   sbool isNull() const override;

   /** @brief Returns an independent copy, which later frames noted here do not change. */
   FrameStats clone() const;

   /** @brief Returns the interval before the last frame, in milliseconds; 0 before the second frame. */
   sdouble getFrameMillis() const;

   /** @brief Returns how many frames were noted. */
   sint getFrames() const;

   /** @brief Returns how many frames came later than Stage::LATE_MILLIS after the one before. */
   sint getLate() const;

   /** @brief Sets when the last frame was, in System::nanoTime() nanoseconds; 0 makes the next frame start afresh. */
   void setLastNanos(slong value);

   /** @brief Forgets every frame, for the start of a run. */
   void reset();

   /** @brief Notes a frame: the first of a run sets the clock, the rest measure against the one before. */
   void note();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::animation

#endif // COM_EXAMPLE_UI_ANIMATION_FRAMESTATS_HPP
