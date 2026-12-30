// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Thumbnail: seek into a file and save one frame as a PNG.
 *
 * Part of the Srishti Video examples. Planar frames convert to RGB24
 * first; toImage() then hands the frame to the image module.
 */
#include "com/srishticpp/image/ImageIO.hpp"
#include "com/srishticpp/lang/Long.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoProcessor.hpp"
#include "com/srishticpp/video/VideoReader.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;
using com::srishticpp::time::Duration;

namespace com::example::video::processing {

class VideoThumbnailDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println(
            "usage: video_thumbnail <in> <out.png> [millis]"_s);
         return;
      }
      VideoReader reader = VideoIO::open(args[0_si]);

      if (args.length() >= 3_si) {
         reader.seek(Duration::ofMillis(Long::parseLong(args[2_si])));
      }
      Optional<VideoFrame> frame = reader.readVideoFrame();

      if (!frame.isPresent()) {
         System::err.println("no frame at that position"_s);
         reader.close();
         return;
      }
      VideoFrame still = frame.get();

      if (!still.canConvertToImage()) {
         still = VideoProcessor::convert(still,
                                         VideoPixelFormat::RGB24);
      }
      com::srishticpp::image::ImageIO::write(
         still.toImage(), args[1_si],
         com::srishticpp::image::ImageFormat::Png);
      System::out.println("wrote "_s + args[1_si]);
      reader.close();
   }
};
} // namespace com::example::video::processing

SRISHTI_MAIN(com::example::video::processing::VideoThumbnailDemo)
