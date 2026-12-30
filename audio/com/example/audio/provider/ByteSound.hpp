/*
 * One open file of the invented byte sound format.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_AUDIO_PROVIDER_BYTESOUND_HPP
#define COM_EXAMPLE_AUDIO_PROVIDER_BYTESOUND_HPP

#include "com/srishticpp/audio/Audio.hpp"
#include "com/srishticpp/audio/AudioChannelLayout.hpp"
#include "com/srishticpp/audio/AudioInfo.hpp"
#include "com/srishticpp/audio/spi/AudioMedia.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/InputStream.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::audio::provider {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::audio::Audio;
using com::srishticpp::audio::AudioChannelLayout;
using com::srishticpp::audio::AudioInfo;
using com::srishticpp::audio::spi::AudioMedia;
/// @endcond

/**
 * @brief One open file of the byte sound format CustomAudioFormatDemo invents.
 *
 * ByteSoundProvider makes one per sound; this is where a real decoder's state
 * would live. The layout is a 7-byte header -- "SGA1", a big-endian 16-bit
 * sample rate, a channel count of 1 or 2 -- followed by signed 8-bit samples,
 * interleaved, to the end of the file.
 *
 * The decoding state lives in a private Data holder. The framework owns the
 * one instance through a SafePointer and never copies it.
 *
 * @since SCPP1.0
 */
class ByteSound final : public AudioMedia {
public:
   /// Size of the file header in bytes.
   static const sint HEADER_BYTES;
   /// Frames decoded per decodeNext() call.
   static const sint BLOCK_FRAMES;

   /**
    * @brief Reads the header from the input.
    *
    * The reference stays valid for the life of this object: the framework
    * guarantees it, and the caller owns the stream, so this class reads it
    * and never closes it.
    *
    * @param input the file, positioned at its start
    * @throws AudioDecodeException when the header is incomplete or the
    * channel count is not 1 or 2
    */
   explicit ByteSound(InputStream& input);

   /**
    * @brief Releases the decoding state; the stream stays open for its owner.
    */
   ~ByteSound() override;

   /**
    * @brief The rate and the layout. There is no frame count, so the sound
    * simply runs to its end.
    *
    * @return the stream information
    */
   AudioInfo info() const override;

   /**
    * @brief Decodes up to BLOCK_FRAMES frames; the framework joins and splits
    * blocks as its callers ask.
    *
    * @return the next block, or empty at the end of the file
    */
   Optional<Audio> decodeNext() override;

   /**
    * @brief Reads up to count bytes, fewer only at the end of the stream.
    *
    * @param input the source
    * @param count how many bytes to read
    * @return the bytes read
    */
   static Array<subyte> readBytes(InputStream& input, sint count);

private:
   struct Data;

   AudioChannelLayout layout() const;

   SafePointer<Data> mData;
};
} // namespace com::example::audio::provider

#endif // COM_EXAMPLE_AUDIO_PROVIDER_BYTESOUND_HPP
