// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Pipeline: compose per-frame processing once, apply it per frame.
 *
 * Part of the Srishti Video examples. Pipelines are immutable and
 * stateless — build once, reuse across frames and threads.
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoPipeline.hpp"
#include "com/srishticpp/video/VideoSource.hpp"
#include "com/srishticpp/video/VideoTranscodeOptions.hpp"
#include "com/srishticpp/video/VideoTranscoder.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::pipeline {

class VideoPipelineDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println(
            "usage: video_pipeline <in> <out.srv>"_s);
         return;
      }
      const VideoPipeline pipeline = VideoPipelineBuilder()
                                     .resize(160_si, 120_si)
                                     .grayscale()
                                     .contrast(1.2_sf)
                                     .build();
      const VideoTranscodeResult result =
         VideoTranscoder::transcode(
            VideoSource::fromPath(args[0_si]),
            com::srishticpp::io::File(args[1_si]),
            VideoTranscodeOptions::Builder()
            .container(VideoContainer::SRV)
            .videoCodec(VideoCodec::RAW)
            .pipeline(pipeline)
            .resolution(160_si, 120_si)
            .build());

      System::out.formatln(
         "processed {} frames through {} steps"_s,
         result.videoFrames(), pipeline.stepCount());
   }
};
} // namespace com::example::video::pipeline

SRISHTI_MAIN(com::example::video::pipeline::VideoPipelineDemo)
