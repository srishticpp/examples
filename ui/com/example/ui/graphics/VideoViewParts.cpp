// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// VideoViewParts: the shared handles of VideoViewDemo's view and controls.
#include "com/example/ui/graphics/VideoViewParts.hpp"

namespace com::example::ui::graphics {

struct VideoViewParts::Data {
   SafePointer<VideoView> dView;
   SafePointer<Button>    dPlay;
   SafePointer<Slider>    dScrub;
   SafePointer<Label>     dPosition;
   SafePointer<Label>     dSaid;
   sbool                  dFollowing = false;
};

VideoViewParts::VideoViewParts() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

VideoViewParts::VideoViewParts(snull) : DefaultObject(null), mData(null) {
}

VideoViewParts::~VideoViewParts() = default;

sbool VideoViewParts::isNull() const {
   return(!mData);
}

SafePointer<VideoView> VideoViewParts::getView() const {
   return(mData->dView);
}

void VideoViewParts::setView(SafePointer<VideoView> value) {
   mData->dView = value;
}

SafePointer<Button> VideoViewParts::getPlay() const {
   return(mData->dPlay);
}

void VideoViewParts::setPlay(SafePointer<Button> value) {
   mData->dPlay = value;
}

SafePointer<Slider> VideoViewParts::getScrub() const {
   return(mData->dScrub);
}

void VideoViewParts::setScrub(SafePointer<Slider> value) {
   mData->dScrub = value;
}

SafePointer<Label> VideoViewParts::getPosition() const {
   return(mData->dPosition);
}

void VideoViewParts::setPosition(SafePointer<Label> value) {
   mData->dPosition = value;
}

SafePointer<Label> VideoViewParts::getSaid() const {
   return(mData->dSaid);
}

void VideoViewParts::setSaid(SafePointer<Label> value) {
   mData->dSaid = value;
}

sbool VideoViewParts::isFollowing() const {
   return(mData->dFollowing);
}

void VideoViewParts::setFollowing(sbool value) {
   mData->dFollowing = value;
}
} // namespace com::example::ui::graphics
