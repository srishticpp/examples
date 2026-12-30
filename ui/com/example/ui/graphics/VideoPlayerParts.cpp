// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// VideoPlayerParts: the shared handles of VideoPlayerDemo's window, view and controls.
#include "com/example/ui/graphics/VideoPlayerParts.hpp"

namespace com::example::ui::graphics {

struct VideoPlayerParts::Data {
   SafePointer<SrishtiWindow> dShell;
   SafePointer<VideoView>     dView;
   SafePointer<Button>        dPlay;
   SafePointer<Slider>        dScrub;
   SafePointer<Label>         dClock;
   SafePointer<Label>         dSaid;
   sbool                      dFollowing = false;
};

VideoPlayerParts::VideoPlayerParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

VideoPlayerParts::VideoPlayerParts(snull) : DefaultObject(null), mData(null) {
}

VideoPlayerParts::~VideoPlayerParts() = default;

sbool VideoPlayerParts::isNull() const {
   return(!mData);
}

SafePointer<SrishtiWindow> VideoPlayerParts::getShell() const {
   return(mData->dShell);
}

void VideoPlayerParts::setShell(SafePointer<SrishtiWindow> value) {
   mData->dShell = value;
}

SafePointer<VideoView> VideoPlayerParts::getView() const {
   return(mData->dView);
}

void VideoPlayerParts::setView(SafePointer<VideoView> value) {
   mData->dView = value;
}

SafePointer<Button> VideoPlayerParts::getPlay() const {
   return(mData->dPlay);
}

void VideoPlayerParts::setPlay(SafePointer<Button> value) {
   mData->dPlay = value;
}

SafePointer<Slider> VideoPlayerParts::getScrub() const {
   return(mData->dScrub);
}

void VideoPlayerParts::setScrub(SafePointer<Slider> value) {
   mData->dScrub = value;
}

SafePointer<Label> VideoPlayerParts::getClock() const {
   return(mData->dClock);
}

void VideoPlayerParts::setClock(SafePointer<Label> value) {
   mData->dClock = value;
}

SafePointer<Label> VideoPlayerParts::getSaid() const {
   return(mData->dSaid);
}

void VideoPlayerParts::setSaid(SafePointer<Label> value) {
   mData->dSaid = value;
}

sbool VideoPlayerParts::isFollowing() const {
   return(mData->dFollowing);
}

void VideoPlayerParts::setFollowing(sbool value) {
   mData->dFollowing = value;
}
} // namespace com::example::ui::graphics
