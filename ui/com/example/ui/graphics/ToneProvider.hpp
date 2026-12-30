// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the provider that adds the invented "TONE" sound format to everything that reads audio.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_TONEPROVIDER_HPP
#define COM_EXAMPLE_UI_GRAPHICS_TONEPROVIDER_HPP

#include "com/srishticpp/audio/AudioIO.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::io;
using namespace com::srishticpp::lang;
using com::srishticpp::audio::AudioCodecCapabilities;
using com::srishticpp::audio::spi::AudioMedia;
using com::srishticpp::audio::spi::AudioMediaProvider;
/// @endcond

/// Adds the invented sound format to everything that reads audio.
class ToneProvider final : public AudioMediaProvider {
public:
   String name() const override;

   Array<AudioCodecCapabilities> capabilities() const override;

   sbool recognizes(const Array<subyte>& header) override;

   SafePointer<AudioMedia> open(InputStream&) override;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_TONEPROVIDER_HPP
