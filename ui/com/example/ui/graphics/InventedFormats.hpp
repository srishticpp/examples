// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the numbers and helpers the two invented media formats of CustomMediaFormatDemo share.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_INVENTEDFORMATS_HPP
#define COM_EXAMPLE_UI_GRAPHICS_INVENTEDFORMATS_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief What the invented ".rings" video and "TONE" sound formats have in
 *        common: the clip's size and pace, the tune both play, and how each
 *        recognizes its own files.
 *
 * A static-only helper: it holds no state.
 */
class InventedFormats final {
public:
   InventedFormats() = delete;

   /// @brief Width of a rings frame, in pixels.
   static const sint WIDTH;
   /// @brief Height of a rings frame, in pixels.
   static const sint HEIGHT;
   /// @brief How many frames a rings clip has.
   static const sint FRAMES;
   /// @brief Frames per second.
   static const sint FPS;
   /// @brief Sound samples per second, for both formats.
   static const sint SAMPLE_RATE;
   /// @brief Sound samples that go with one picture.
   static const sint SAMPLES_PER_SHOT;

   /**
    * @brief One sample of the tune at @p time seconds: three plucked notes a second.
    * @param time seconds from the start
    * @return the sample, within -0.3 and 0.3
    */
   static sfloat tuneAt(sdouble time);

   /**
    * @brief Whether @p bytes begin with the bytes of @p magic.
    * @param bytes the first bytes of a file
    * @param magic the signature a format's files start with
    * @return true when the signature is there
    */
   static sbool startsWith(const Array<subyte>& bytes, const String& magic);
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_INVENTEDFORMATS_HPP
