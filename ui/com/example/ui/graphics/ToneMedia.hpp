// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the decoder of the invented "TONE" sound format CustomMediaFormatDemo plays.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_TONEMEDIA_HPP
#define COM_EXAMPLE_UI_GRAPHICS_TONEMEDIA_HPP

#include "com/srishticpp/audio/AudioIO.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::audio::Audio;
using com::srishticpp::audio::AudioChannelLayout;
using com::srishticpp::audio::AudioCodec;
using com::srishticpp::audio::AudioFileFormat;
using com::srishticpp::audio::AudioInfo;
using com::srishticpp::audio::spi::AudioMedia;
/// @endcond

/// A decoder for the invented sound format: two seconds of the tune, a tenth of a second at a time.
class ToneMedia final : public AudioMedia {
public:
   /// @brief A decoder positioned at the start.
   ToneMedia();

   AudioInfo info() const override;

   Optional<Audio> decodeNext() override;

private:
   struct Data {
      sint dNext = 0_si;
   };

   SafePointer<Data> mData;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_TONEMEDIA_HPP
