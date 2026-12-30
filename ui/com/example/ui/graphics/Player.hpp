// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: VideoPlaybackDemo's window half -- the picture and the controls that say where it is
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_PLAYER_HPP
#define COM_EXAMPLE_UI_GRAPHICS_PLAYER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief The window's own half: the picture and what says where it is.
 *
 * @details Copies share one state: the controls' listeners and the tasks the reader
 * posts to the UI thread each hold a copy, so all of them write the same
 * widgets. Not synchronized; touched only on the UI thread.
 */
class Player final : public DefaultObject {
public:
   /** @brief Makes the player with no widgets yet and an unknown duration. */
   Player();

   /** @brief Makes the null-state player. */
   Player(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~Player() override;

   /** @brief Whether this is the null-state player. */
   sbool isNull() const override;

   /** @brief The frame on the screen. */
   SafePointer<ImageView> getPicture() const;

   /** @brief Sets the frame on the screen. */
   void setPicture(SafePointer<ImageView> value);

   /** @brief The line that says where the frame on the screen is. */
   SafePointer<Label> getPosition() const;

   /** @brief Sets the line that says where the frame on the screen is. */
   void setPosition(SafePointer<Label> value);

   /** @brief The slider that shows and moves the position. */
   SafePointer<Slider> getScrub() const;

   /** @brief Sets the slider that shows and moves the position. */
   void setScrub(SafePointer<Slider> value);

   /** @brief The Play and Pause button. */
   SafePointer<Button> getPlay() const;

   /** @brief Sets the Play and Pause button. */
   void setPlay(SafePointer<Button> value);

   /** @brief The switch that loops the video. */
   SafePointer<Switch> getLoop() const;

   /** @brief Sets the switch that loops the video. */
   void setLoop(SafePointer<Switch> value);

   /** @brief The banner that reports a file the reader could not read. */
   SafePointer<Banner> getNotice() const;

   /** @brief Sets the banner that reports a file the reader could not read. */
   void setNotice(SafePointer<Banner> value);

   /** @brief The video's length in milliseconds; zero while it is unknown. */
   slong getDurationMillis() const;

   /** @brief Sets the video's length in milliseconds; zero while it is unknown. */
   void setDurationMillis(slong value);

   /** @brief Whether the slider is being written from the picture, so answering its own change does not seek the reader to where it already is. */
   sbool isFollowing() const;

   /** @brief Sets whether the slider is being written from the picture, so answering its own change does not seek the reader to where it already is. */
   void setFollowing(sbool value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_PLAYER_HPP
