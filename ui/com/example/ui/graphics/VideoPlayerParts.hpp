// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the widgets VideoPlayerDemo's buttons and its following loop share
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_VIDEOPLAYERPARTS_HPP
#define COM_EXAMPLE_UI_GRAPHICS_VIDEOPLAYERPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief What the buttons and the following loop share.
 *
 * @details Copies share one state: every listener and each turn of the following
 * loop holds a copy, so the flag the loop raises while it moves the slider is
 * the one the slider's listener reads. Not synchronized; touched only on the UI
 * thread.
 */
class VideoPlayerParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no widgets yet, not following. */
   VideoPlayerParts();

   /** @brief Makes the null-state parts. */
   VideoPlayerParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~VideoPlayerParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The window the player stands in. */
   SafePointer<SrishtiWindow> getShell() const;

   /** @brief Sets the window the player stands in. */
   void setShell(SafePointer<SrishtiWindow> value);

   /** @brief The view that plays the video. */
   SafePointer<VideoView> getView() const;

   /** @brief Sets the view that plays the video. */
   void setView(SafePointer<VideoView> value);

   /** @brief The Play and Pause button. */
   SafePointer<Button> getPlay() const;

   /** @brief Sets the Play and Pause button. */
   void setPlay(SafePointer<Button> value);

   /** @brief The slider that shows and moves the position. */
   SafePointer<Slider> getScrub() const;

   /** @brief Sets the slider that shows and moves the position. */
   void setScrub(SafePointer<Slider> value);

   /** @brief The line that says where the video is. */
   SafePointer<Label> getClock() const;

   /** @brief Sets the line that says where the video is. */
   void setClock(SafePointer<Label> value);

   /** @brief The line that says what happened last. */
   SafePointer<Label> getSaid() const;

   /** @brief Sets the line that says what happened last. */
   void setSaid(SafePointer<Label> value);

   /** @brief Whether the slider is being written from the view, so its listener does not seek to where the view already is. */
   sbool isFollowing() const;

   /** @brief Sets whether the slider is being written from the view, so its listener does not seek to where the view already is. */
   void setFollowing(sbool value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_VIDEOPLAYERPARTS_HPP
