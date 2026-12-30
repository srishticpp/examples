/*
 * Registers the invented grey video format with VideoIO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_VIDEO_PROVIDER_GREYVIDEOPROVIDER_HPP
#define COM_EXAMPLE_VIDEO_PROVIDER_GREYVIDEOPROVIDER_HPP

#include "com/srishticpp/collection/ArrayList.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/video/VideoFormat.hpp"
#include "com/srishticpp/video/spi/VideoMedia.hpp"
#include "com/srishticpp/video/spi/VideoMediaInput.hpp"
#include "com/srishticpp/video/spi/VideoMediaProvider.hpp"

namespace com::example::video::provider {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::collection::ArrayList;
using com::srishticpp::video::VideoFormat;
using com::srishticpp::video::spi::VideoMedia;
using com::srishticpp::video::spi::VideoMediaInput;
using com::srishticpp::video::spi::VideoMediaProvider;
/// @endcond

/**
 * @brief What CustomVideoFormatDemo registers: which formats, how to recognize
 * one, and how to open it.
 *
 * Stateless; each open() makes a new GreyVideo.
 *
 * @since SCPP1.0
 */
class GreyVideoProvider final : public VideoMediaProvider {
public:

   /**
    * @brief The provider's registered name, used to unregister it.
    *
    * @return "grey-video"
    */
   String name() const override;

   /**
    * @brief The formats shown to anything asking what can be read.
    *
    * @return one format, UNKNOWN container, extension "sgv"
    */
   ArrayList<VideoFormat> formats() const override;

   /**
    * @brief Judges by content rather than file name: the magic "SGV1".
    *
    * @param input the file; whatever is read here is put back for open()
    * @return true when the file starts with "SGV1"
    */
   sbool recognizes(VideoMediaInput input) override;

   /**
    * @brief Opens a recognized file.
    *
    * @param input the file
    * @return a new GreyVideo reading it
    */
   SafePointer<VideoMedia> open(VideoMediaInput input) override;
};
} // namespace com::example::video::provider

#endif // COM_EXAMPLE_VIDEO_PROVIDER_GREYVIDEOPROVIDER_HPP
