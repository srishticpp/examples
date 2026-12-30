// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the decoder of the invented "TONE" sound format CustomMediaFormatDemo plays; implementation.
#include "com/example/ui/graphics/ToneMedia.hpp"

#include "com/example/ui/graphics/InventedFormats.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/audio/AudioChannelLayout.hpp"
#include "com/srishticpp/audio/AudioCodec.hpp"

namespace com::example::ui::graphics {

ToneMedia::ToneMedia() : mData(SafePointer<Data>::create()) {
}

AudioInfo ToneMedia::info() const {
   return(AudioInfo::Builder(AudioFileFormat::UNKNOWN, AudioCodec::UNKNOWN).sampleRate(InventedFormats::SAMPLE_RATE)
          .channelLayout(AudioChannelLayout::mono()).build());
}

Optional<Audio> ToneMedia::decodeNext() {
   if (mData->dNext >= 20_si) {
      return(Optional<Audio>::empty());
   }
   const sint           block = InventedFormats::SAMPLE_RATE / 10_si;
   DynamicArray<sfloat> samples(block);

   for (sint i = 0_si; i < block; ++i) {
      const sdouble seconds = static_cast<sdouble>(mData->dNext * block + i) /
                              static_cast<sdouble>(InventedFormats::SAMPLE_RATE);

      samples.add(InventedFormats::tuneAt(seconds));
   }
   ++mData->dNext;
   return(Optional<Audio>::of(Audio::of(InventedFormats::SAMPLE_RATE, AudioChannelLayout::mono(),
                                        Array<Array<sfloat> >::of(samples.releaseAsArray()))));
}
} // namespace com::example::ui::graphics
