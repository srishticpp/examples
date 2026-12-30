// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the provider that adds the invented ".rings" video format to everything that reads video.
#pragma once

#ifndef COM_EXAMPLE_UI_GRAPHICS_RINGSPROVIDER_HPP
#define COM_EXAMPLE_UI_GRAPHICS_RINGSPROVIDER_HPP

#include "com/srishticpp/video/VideoFormat.hpp"
#include "com/srishticpp/video/spi/VideoMediaProvider.hpp"

namespace com::example::ui::graphics {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::video;
using namespace com::srishticpp::video::spi;
using com::srishticpp::collection::ArrayList;
/// @endcond

/// Adds the invented ".rings" video format to everything that reads video.
class RingsProvider final : public VideoMediaProvider {
public:
   String name() const override;

   ArrayList<VideoFormat> formats() const override;

   sbool recognizes(VideoMediaInput input) override;

   SafePointer<VideoMedia> open(VideoMediaInput) override;
};
} // namespace com::example::ui::graphics

#endif // COM_EXAMPLE_UI_GRAPHICS_RINGSPROVIDER_HPP
