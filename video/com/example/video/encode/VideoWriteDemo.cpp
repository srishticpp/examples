// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Write: synthesize a moving gradient and write an SRV clip.
 *
 * Part of the Srishti Video examples. The SRV container is the built-in
 * deterministic reference format (raw video); pass a .avi name to write
 * a standard AVI instead (RGB24 required).
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/VideoWriterBuilder.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::encode {

class VideoWriteDemo {
public:
   static void main(const Array<String>& args) {
      const String path = (args.length() > 0_si) ? args[0_si]
                                                  : "clip.srv"_s;
      const sint           width     = 320_si;
      const sint           height    = 240_si;
      const VideoContainer container = path.endsWithIgnoreCase(".avi"_s) ? VideoContainer::AVI
                                                                             : VideoContainer::SRV;
      VideoWriter writer = VideoWriterBuilder::forPath(path)
                           .container(container)
                           .videoCodec(VideoCodec::RAW)
                           .resolution(width, height)
                           .frameRate(FrameRate::fps30())
                           .overwrite(true)
                           .build();

      for (slong i = 0_sl; i < 90_sl; ++i) {     // three seconds
         DynamicArray<subyte> pixelsBuffer(width * height * 3_si);

         for (sint p = 0_si; p < (width * height * 3_si); ++p) {
            pixelsBuffer.add(static_cast<subyte>(p / 512_si + i * 2_sl));
         }
         Array<subyte> pixels = pixelsBuffer.releaseAsArray();
         writer.writeVideoFrame(
            VideoFrame::Builder()
            .size(width, height)
            .pixelFormat(VideoPixelFormat::RGB24)
            .sharePlane(0_si, pixels, width * 3_si)
            .presentationTime(VideoTime(i, TimeBase(1_sl, 30_sl)))
            .keyFrame(true)
            .build());
      }
      writer.finish();
      writer.close();
      System::out.println("wrote "_s + path);
   }
};
} // namespace com::example::video::encode

SRISHTI_MAIN(com::example::video::encode::VideoWriteDemo)
