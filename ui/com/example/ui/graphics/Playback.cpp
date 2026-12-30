// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Playback: the orders VideoPlaybackDemo's window gives its reader thread, under one lock.
#include "com/example/ui/graphics/Playback.hpp"

namespace com::example::ui::graphics {

struct Playback::Data {
   // Guards every field below; the window and the reader both take it.
   ReentrantLock dLock;
   sbool         dPlaying = true;
   sbool         dLooping = true;
   sbool         dClosing = false;
   sbool         dSeeking = false;
   Duration      dSeekTo  = Duration::ofMillis(0_sl);
};

Playback::Playback() : DefaultObject(), mData(SafePointer<Data>::create()) {
}

Playback::Playback(snull) : DefaultObject(null), mData(null) {
}

Playback::~Playback() = default;

sbool Playback::isNull() const {
   return(!mData);
}

sbool Playback::isPlaying() const {
   return(mData->dPlaying);
}

void Playback::setPlaying(sbool value) {
   mData->dPlaying = value;
}

sbool Playback::isLooping() const {
   return(mData->dLooping);
}

void Playback::setLooping(sbool value) {
   mData->dLooping = value;
}

sbool Playback::isClosing() const {
   return(mData->dClosing);
}

void Playback::setClosing(sbool value) {
   mData->dClosing = value;
}

sbool Playback::isSeeking() const {
   return(mData->dSeeking);
}

void Playback::setSeeking(sbool value) {
   mData->dSeeking = value;
}

Duration Playback::getSeekTo() const {
   return(mData->dSeekTo);
}

void Playback::setSeekTo(const Duration& value) {
   mData->dSeekTo = value;
}

UniqueLock Playback::lock() {
   return(mData->dLock.lock());
}
} // namespace com::example::ui::graphics
