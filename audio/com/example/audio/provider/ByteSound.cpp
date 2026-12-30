/*
 * One open file of the invented byte sound format.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/audio/provider/ByteSound.hpp"
#include "com/srishticpp/audio/AudioCodec.hpp"
#include "com/srishticpp/audio/AudioDecodeException.hpp"
#include "com/srishticpp/audio/AudioFileFormat.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/String.hpp"

using namespace com::srishticpp::audio;

namespace com::example::audio::provider {

const sint ByteSound::HEADER_BYTES = 7_si;
const sint ByteSound::BLOCK_FRAMES = 256_si;

struct ByteSound::Data {
   explicit Data(InputStream& input)
      : dInput(input) {
   }

   // Borrowed from the framework for this object's lifetime (see the
   // constructor), so it is a reference rather than an owning handle.
   InputStream& dInput;
   sint         dRate { 0_si };
   sint         dChannels { 0_si };
};

ByteSound::ByteSound(InputStream& input)
   : mData(SafePointer<Data>::create(input)) {
   const Array<subyte> header = readBytes(mData->dInput, HEADER_BYTES);

   if (header.length() < HEADER_BYTES) {
      throw AudioDecodeException("Truncated byte sound: the header is incomplete"_s);
   }
   mData->dRate     = (static_cast<sint>(header[4_si]) << 8_si) | static_cast<sint>(header[5_si]);
   mData->dChannels = static_cast<sint>(header[6_si]);
   if (mData->dChannels != 1_si && mData->dChannels != 2_si) {
      throw AudioDecodeException(String::format("Unsupported byte sound: bad channel count [channels={}]"_s,
                                                mData->dChannels));
   }
}

ByteSound::~ByteSound() = default;

AudioInfo ByteSound::info() const {
   return(AudioInfo::Builder(AudioFileFormat::UNKNOWN, AudioCodec::UNKNOWN).sampleRate(mData->dRate)
          .channelLayout(layout()).build());
}

Optional<Audio> ByteSound::decodeNext() {
   const sint          channels = mData->dChannels;
   const Array<subyte> bytes    = readBytes(mData->dInput, BLOCK_FRAMES * channels);
   const sint          frames   = bytes.length() / channels;

   if (frames == 0_si) {
      return(Optional<Audio>::empty());
   }
   DynamicArray<Array<sfloat> > planes(channels);

   for (sint channel = 0_si; channel < channels; ++channel) {
      DynamicArray<sfloat> plane(frames);

      for (sint frame = 0_si; frame < frames; ++frame) {
         plane.add(static_cast<sfloat>(static_cast<sbyte>(bytes[frame * channels + channel])) / 128.0_sf);
      }
      planes.add(plane.releaseAsArray());
   }
   return(Optional<Audio>::of(Audio::of(mData->dRate, layout(), planes.releaseAsArray())));
}

Array<subyte> ByteSound::readBytes(InputStream& input, sint count) {
   DynamicArray<subyte> bytes(count);

   while (bytes.size() < count) {
      if (input.read(bytes, bytes.size(), count - bytes.size()) < 0_si) {
         break;
      }
   }
   return(bytes.releaseAsArray());
}

AudioChannelLayout ByteSound::layout() const {
   return(mData->dChannels == 1_si ? AudioChannelLayout::mono() : AudioChannelLayout::stereo());
}
} // namespace com::example::audio::provider
