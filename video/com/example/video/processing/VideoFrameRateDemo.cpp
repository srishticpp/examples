// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Frame rate: retime a clip onto a different output grid.
 *
 * Part of the Srishti Video examples. DROP_DUPLICATE reuses frames with
 * zero pixel work; BLEND averages neighbors for smoother motion.
 */
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Long.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/FrameRateConversionMethod.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoSource.hpp"
#include "com/srishticpp/video/VideoTranscodeOptions.hpp"
#include "com/srishticpp/video/VideoTranscoder.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::processing {

class VideoFrameRateDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println(
            "usage: video_framerate <in> <out.srv> [fps]"_s);
         return;
      }
      const slong fps = (args.length() >= 3_si)
                        ? Long::parseLong(args[2_si]) : 60_sl;
      const VideoTranscodeResult result =
         VideoTranscoder::transcode(
            VideoSource::fromPath(args[0_si]),
            com::srishticpp::io::File(args[1_si]),
            VideoTranscodeOptions::Builder()
            .container(VideoContainer::SRV)
            .videoCodec(VideoCodec::RAW)
            .frameRate(FrameRate(fps, 1_sl))
            .frameRateMethod(FrameRateConversionMethod::BLEND)
            .build());

      System::out.formatln("wrote {} frames at {} fps"_s, result.videoFrames(), fps);
   }
};
} // namespace com::example::video::processing

SRISHTI_MAIN(com::example::video::processing::VideoFrameRateDemo)
