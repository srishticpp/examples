/*
 * One open file of the invented grey video format.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_VIDEO_PROVIDER_GREYVIDEO_HPP
#define COM_EXAMPLE_VIDEO_PROVIDER_GREYVIDEO_HPP

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/video/SeekMode.hpp"
#include "com/srishticpp/video/VideoMetadata.hpp"
#include "com/srishticpp/video/spi/VideoMedia.hpp"
#include "com/srishticpp/video/spi/VideoMediaInput.hpp"
#include "com/srishticpp/video/spi/VideoMediaSink.hpp"

namespace com::example::video::provider {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::time::Duration;
using com::srishticpp::video::SeekMode;
using com::srishticpp::video::VideoMetadata;
using com::srishticpp::video::spi::VideoMedia;
using com::srishticpp::video::spi::VideoMediaInput;
using com::srishticpp::video::spi::VideoMediaSink;
/// @endcond

/**
 * @brief One open file of the grey video format CustomVideoFormatDemo invents.
 *
 * GreyVideoProvider makes one per video; this is where a real decoder's state
 * would live. The layout is an 8-byte header -- "SGV1", width, height, frame
 * count, frames per second, one byte each -- followed by each frame's
 * width * height grey bytes.
 *
 * The decoding cursor lives in a private Data holder. The framework owns the
 * one instance through a SafePointer and never copies it.
 *
 * @since SCPP1.0
 */
class GreyVideo final : public VideoMedia {
public:
   /// Size of the file header in bytes.
   static const sint HEADER_BYTES;

   /**
    * @brief Reads the header from the input.
    *
    * @param input the file, positioned at its start
    * @throws VideoDecodeException when the header is incomplete
    */
   explicit GreyVideo(VideoMediaInput input);

   /**
    * @brief Releases the decoding state; the framework closes the input.
    */
   ~GreyVideo() override;

   /**
    * @brief Describes the file: one grey video track and its duration.
    *
    * @return the metadata, asked once on opening
    */
   VideoMetadata metadata() override;

   /**
    * @brief Decodes the next frame into the sink.
    *
    * @param sink where the frame goes
    * @return false once the video has ended
    * @throws VideoDecodeException when a frame is incomplete
    */
   sbool decodeNext(VideoMediaSink& sink) override;

   /**
    * @brief Seekable when the input is.
    *
    * @return whether seek() may be called
    */
   sbool isSeekable() const override;

   /**
    * @brief Moves to the frame at the given time; every frame is independent,
    * so this lands exactly.
    *
    * @param position the time to move to
    * @param mode how exactly to land (unused: always exact here)
    */
   void seek(const Duration& position, const SeekMode& mode) override;

   /**
    * @brief Releases nothing: the framework closes the input.
    */
   void close() override;

   /**
    * @brief Reads exactly count bytes, or fewer only at the end of the file.
    *
    * @param input the source
    * @param count how many bytes to read
    * @return the bytes read
    */
   static Array<subyte> readBytes(VideoMediaInput& input, sint count);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::video::provider

#endif // COM_EXAMPLE_VIDEO_PROVIDER_GREYVIDEO_HPP
