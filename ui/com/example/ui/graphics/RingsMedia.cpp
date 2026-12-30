// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the decoder of the invented ".rings" video format CustomMediaFormatDemo plays; implementation.
#include "com/example/ui/graphics/RingsMedia.hpp"

#include "com/example/ui/graphics/InventedFormats.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/audio/AudioChannelLayout.hpp"
#include "com/srishticpp/audio/AudioCodec.hpp"
#include "com/srishticpp/audio/AudioSampleFormat.hpp"
#include "com/srishticpp/audio/AudioStreamFormat.hpp"

namespace com::example::ui::graphics {

RingsMedia::RingsMedia() : mData(SafePointer<Data>::create()) {
}

VideoMetadata RingsMedia::metadata() {
   return(VideoMetadata::Builder().container(VideoContainer::UNKNOWN)
          .duration(Duration::ofMillis(static_cast<slong>(InventedFormats::FRAMES) * 1000_sl /
                                       static_cast<slong>(InventedFormats::FPS)))
          .addVideoTrack(VideoTrack::Builder().index(0_si).codec(VideoCodec::UNKNOWN)
                         .codedSize(InventedFormats::WIDTH, InventedFormats::HEIGHT)
                         .frameRate(FrameRate::fps24()).pixelFormat(VideoPixelFormat::RGB24)
                         .timeBase(TimeBase(1_sl, static_cast<slong>(InventedFormats::FPS))).build())
          .addAudioTrack(AudioTrack::Builder().index(1_si).codec(AudioCodec::UNKNOWN)
                         .timeBase(TimeBase(1_sl, static_cast<slong>(InventedFormats::SAMPLE_RATE)))
                         .format(AudioStreamFormat(InventedFormats::SAMPLE_RATE, AudioSampleFormat::FLOAT32,
                                                   AudioChannelLayout::mono())).build())
          .build());
}

sbool RingsMedia::decodeNext(VideoMediaSink& sink) {
   if (mData->dNext >= InventedFormats::FRAMES) {
      return(false);
   }
   sink.addVideoFrame(picture(mData->dNext));
   sink.addAudioFrame(sound(mData->dNext));
   ++mData->dNext;
   return(true);
}

sbool RingsMedia::isSeekable() const {
   return(true);
}

void RingsMedia::seek(const Duration& position, const SeekMode&) {
   mData->dNext = static_cast<sint>(position.toMillis() * static_cast<slong>(InventedFormats::FPS) / 1000_sl);
}

void RingsMedia::close() {
}

VideoFrame RingsMedia::picture(sint index) {
   DynamicArray<subyte> pixels(InventedFormats::WIDTH *InventedFormats::HEIGHT * 3_si);

   for (sint y = 0_si; y < InventedFormats::HEIGHT; ++y) {
      for (sint x = 0_si; x < InventedFormats::WIDTH; ++x) {
         const sint dx     = x - InventedFormats::WIDTH / 2_si;
         const sint dy     = y - InventedFormats::HEIGHT / 2_si;
         const sint radius = static_cast<sint>(Math::sqrt(static_cast<sdouble>(dx * dx + dy * dy)));
         const sint ring   = (radius - index * 2_si) & 31_si;

         pixels.add(static_cast<subyte>(ring * 8_si));
         pixels.add(static_cast<subyte>(120_si + ring * 3_si));
         pixels.add(static_cast<subyte>(255_si - ring * 8_si));
      }
   }
   return(VideoFrame::Builder().size(InventedFormats::WIDTH, InventedFormats::HEIGHT)
          .pixelFormat(VideoPixelFormat::RGB24)
          .presentationTime(VideoTime(static_cast<slong>(index),
                                      TimeBase(1_sl, static_cast<slong>(InventedFormats::FPS))))
          .plane(0_si, pixels.releaseAsArray(), InventedFormats::WIDTH * 3_si).build());
}

TimedAudioFrame RingsMedia::sound(sint index) {
   DynamicArray<sfloat> samples(InventedFormats::SAMPLES_PER_SHOT);

   for (sint i = 0_si; i < InventedFormats::SAMPLES_PER_SHOT; ++i) {
      const sdouble seconds = static_cast<sdouble>(index * InventedFormats::SAMPLES_PER_SHOT + i) /
                              static_cast<sdouble>(InventedFormats::SAMPLE_RATE);

      samples.add(InventedFormats::tuneAt(seconds));
   }
   return(TimedAudioFrame(Audio::of(InventedFormats::SAMPLE_RATE, AudioChannelLayout::mono(),
                                    Array<Array<sfloat> >::of(samples.releaseAsArray())),
                          VideoTime(static_cast<slong>(index * InventedFormats::SAMPLES_PER_SHOT),
                                    TimeBase(1_sl, static_cast<slong>(InventedFormats::SAMPLE_RATE)))));
}
} // namespace com::example::ui::graphics
