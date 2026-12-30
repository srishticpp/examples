// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Player: the shared handles of VideoPlaybackDemo's picture and controls.
#include "com/example/ui/graphics/Player.hpp"

namespace com::example::ui::graphics {

struct Player::Data {
   SafePointer<ImageView> dPicture;
   SafePointer<Label>     dPosition;
   SafePointer<Slider>    dScrub;
   SafePointer<Button>    dPlay;
   SafePointer<Switch>    dLoop;
   SafePointer<Banner>    dNotice;
   slong                  dDurationMillis = 0_sl;
   sbool                  dFollowing      = false;
};

Player::Player() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

Player::Player(snull) : DefaultObject(null), mData(null) {
}

Player::~Player() = default;

sbool Player::isNull() const {
   return(!mData);
}

SafePointer<ImageView> Player::getPicture() const {
   return(mData->dPicture);
}

void Player::setPicture(SafePointer<ImageView> value) {
   mData->dPicture = value;
}

SafePointer<Label> Player::getPosition() const {
   return(mData->dPosition);
}

void Player::setPosition(SafePointer<Label> value) {
   mData->dPosition = value;
}

SafePointer<Slider> Player::getScrub() const {
   return(mData->dScrub);
}

void Player::setScrub(SafePointer<Slider> value) {
   mData->dScrub = value;
}

SafePointer<Button> Player::getPlay() const {
   return(mData->dPlay);
}

void Player::setPlay(SafePointer<Button> value) {
   mData->dPlay = value;
}

SafePointer<Switch> Player::getLoop() const {
   return(mData->dLoop);
}

void Player::setLoop(SafePointer<Switch> value) {
   mData->dLoop = value;
}

SafePointer<Banner> Player::getNotice() const {
   return(mData->dNotice);
}

void Player::setNotice(SafePointer<Banner> value) {
   mData->dNotice = value;
}

slong Player::getDurationMillis() const {
   return(mData->dDurationMillis);
}

void Player::setDurationMillis(slong value) {
   mData->dDurationMillis = value;
}

sbool Player::isFollowing() const {
   return(mData->dFollowing);
}

void Player::setFollowing(sbool value) {
   mData->dFollowing = value;
}
} // namespace com::example::ui::graphics
