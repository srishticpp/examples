// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Convert: one-call transcoding with progress reporting.
 *
 * Part of the Srishti Video examples. VideoTranscoder carries tracks
 * over per the options; unset values keep the source's codec, geometry,
 * and timing.
 */
#include "com/example/video/processing/PrintProgress.hpp"

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoSource.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/VideoTranscodeOptions.hpp"
#include "com/srishticpp/video/VideoTranscoder.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;

namespace com::example::video::processing {

class VideoConvertDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println("usage: video_convert <in> <out.avi>"_s);
         return;
      }
      const VideoTranscodeResult result =
         VideoTranscoder::transcode(
            VideoSource::fromPath(args[0_si]), File(args[1_si]),
            VideoTranscodeOptions::Builder()
            .container(VideoContainer::AVI)
            .videoCodec(VideoCodec::RAW)
            .pixelFormat(VideoPixelFormat::RGB24)
            .build(),
            SafePointer<PrintProgress>::create(),
            CancellationToken());

      System::out.println("video frames: "_s +
                          String::valueOf(result.videoFrames()));
      System::out.println("audio frames: "_s +
                          String::valueOf(result.audioFrames()));
   }
};
} // namespace com::example::video::processing

SRISHTI_MAIN(com::example::video::processing::VideoConvertDemo)
