/*
 * Progress listener VideoConvertDemo prints percentages with.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_VIDEO_PROCESSING_PRINTPROGRESS_HPP
#define COM_EXAMPLE_VIDEO_PROCESSING_PRINTPROGRESS_HPP

#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/video/VideoProgressListener.hpp"
#include "com/srishticpp/video/VideoTime.hpp"

namespace com::example::video::processing {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::video::VideoProgressListener;
using com::srishticpp::video::VideoTime;
/// @endcond

/**
 * @brief Prints transcoding progress as a whole percentage, one line per report.
 *
 * Stateless. A negative progress means the total is unknown, and is skipped.
 *
 * @since SCPP1.0
 */
class PrintProgress final : public VideoProgressListener {
public:

   /**
    * @brief Prints the progress when it is known.
    *
    * @param progress the fraction done, from 0 to 1, or negative when unknown
    * @param position the media time reached (unused)
    */
   void onProgress(sdouble progress, const VideoTime& position) override;
};
} // namespace com::example::video::processing

#endif // COM_EXAMPLE_VIDEO_PROCESSING_PRINTPROGRESS_HPP
