/*
 * Registers the invented byte sound format with AudioIO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUDIO_PROVIDER_BYTESOUNDPROVIDER_HPP
#define COM_EXAMPLE_AUDIO_PROVIDER_BYTESOUNDPROVIDER_HPP

#include "com/srishticpp/audio/AudioCodecCapabilities.hpp"
#include "com/srishticpp/audio/spi/AudioMediaProvider.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::audio::provider {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::audio::AudioCodecCapabilities;
using com::srishticpp::audio::spi::AudioMedia;
using com::srishticpp::audio::spi::AudioMediaProvider;
/// @endcond

/**
 * @brief What CustomAudioFormatDemo registers: how to recognize a byte sound
 * file and how to open it.
 *
 * Stateless; each open() makes a new ByteSound.
 *
 * @since SCPP1.0
 */
class ByteSoundProvider final : public AudioMediaProvider {
public:

   /**
    * @brief The provider's registered name, used to unregister it.
    *
    * @return "byte-sound"
    */
   String name() const override;

   /**
    * @brief Listed by AudioSystem::codecCapabilities(). The framework has no
    * constant for this format, so there is nothing to list; a provider adding
    * AAC would declare AudioCodec::AAC in AudioFileFormat::MP4 here.
    *
    * @return an empty array
    */
   Array<AudioCodecCapabilities> capabilities() const override;

   /**
    * @brief Recognizes the magic "SGA1".
    *
    * @param header the first 64 bytes of the file, or all of it when shorter
    * @return true when the file starts with "SGA1"
    */
   sbool recognizes(const Array<subyte>& header) override;

   /**
    * @brief Opens a recognized file.
    *
    * @param input the file
    * @return a new ByteSound reading it
    */
   SafePointer<AudioMedia> open(InputStream& input) override;
};
} // namespace com::example::audio::provider

#endif // COM_EXAMPLE_AUDIO_PROVIDER_BYTESOUNDPROVIDER_HPP
