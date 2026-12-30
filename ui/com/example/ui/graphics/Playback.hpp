// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: what VideoPlaybackDemo's reader thread is told to do, shared by the window and the reader
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_PLAYBACK_HPP
#define COM_EXAMPLE_UI_GRAPHICS_PLAYBACK_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/concurrent/ReentrantLock.hpp"
#include "com/srishticpp/time/Duration.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::concurrent;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
/// @endcond

/**
 * @brief What the reader is told to do: play or pause, loop, seek, or close.
 *
 * @details Copies share one state: the window's controls and the reader thread each
 * hold a copy, so an order given through one is read through the other. The
 * fields are not synchronized on their own: hold lock() around every read and
 * write, as the window and the reader both do.
 */
class Playback final : public DefaultObject {
public:
   /** @brief Makes the orders for a fresh reader: playing, looping, not seeking, not closing. */
   Playback();

   /** @brief Makes the null-state playback. */
   Playback(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~Playback() override;

   /** @brief Whether this is the null-state playback. */
   sbool isNull() const override;

   /** @brief Whether the reader plays rather than holds the frame it shows. */
   sbool isPlaying() const;

   /** @brief Sets whether the reader plays rather than holds the frame it shows. */
   void setPlaying(sbool value);

   /** @brief Whether the reader starts again from the beginning at the end. */
   sbool isLooping() const;

   /** @brief Sets whether the reader starts again from the beginning at the end. */
   void setLooping(sbool value);

   /** @brief Whether the window is closing, so the reader should stop. */
   sbool isClosing() const;

   /** @brief Sets whether the window is closing, so the reader should stop. */
   void setClosing(sbool value);

   /** @brief Whether a seek is waiting for the reader to take it. */
   sbool isSeeking() const;

   /** @brief Sets whether a seek is waiting for the reader to take it. */
   void setSeeking(sbool value);

   /** @brief Where the waiting seek goes. */
   Duration getSeekTo() const;

   /** @brief Sets where the waiting seek goes. */
   void setSeekTo(const Duration& value);

   /** @brief Takes the lock every read and write of the orders is made under; it is released with the guard returned. */
   [[nodiscard]] UniqueLock lock();

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_PLAYBACK_HPP
