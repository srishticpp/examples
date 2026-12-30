// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the decoder of the invented ".rings" video format CustomMediaFormatDemo plays.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_RINGSMEDIA_HPP
#define COM_EXAMPLE_UI_GRAPHICS_RINGSMEDIA_HPP

#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/video/TimedAudioFrame.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoMetadata.hpp"
#include "com/srishticpp/video/spi/VideoMediaProvider.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::video;
using namespace com::srishticpp::video::spi;
using com::srishticpp::audio::Audio;
using com::srishticpp::audio::AudioChannelLayout;
using com::srishticpp::audio::AudioCodec;
using com::srishticpp::audio::AudioSampleFormat;
using com::srishticpp::audio::AudioStreamFormat;
/// @endcond

/// A decoder for the invented video format: rings of colour, and the tune.
class RingsMedia final : public VideoMedia {
public:
   /// @brief A decoder positioned at the start.
   RingsMedia();

   VideoMetadata metadata() override;

   sbool decodeNext(VideoMediaSink& sink) override;

   sbool isSeekable() const override;

   void seek(const Duration& position, const SeekMode&) override;

   void close() override;

private:
   static VideoFrame picture(sint index);

   static TimedAudioFrame sound(sint index);

   struct Data {
      sint dNext = 0_si;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_RINGSMEDIA_HPP
