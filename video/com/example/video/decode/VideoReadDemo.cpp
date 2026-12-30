// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Read: decode a file frame by frame and print timing.
 *
 * Part of the Srishti Video examples. readVideoFrame() returns an empty
 * Optional at end of stream; frames carry exact rational timestamps.
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoReader.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::decode {

class VideoReadDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: video_read <file>"_s);
         return;
      }
      VideoReader reader = VideoIO::open(args[0_si]);
      slong       count  = 0_sl;

      while (true) {
         Optional<VideoFrame> frame = reader.readVideoFrame();

         if (!frame.isPresent()) {
            break;
         }
         if (count < 5_sl) {
            System::out.formatln(
               "frame {} pts={}ms{}"_s, count, frame.get().presentationTime()
               .toDuration().toMillis(), (frame.get().isKeyFrame() ? " key"_s : ""_s));
         }
         ++count;
      }
      System::out.println(String::valueOf(count) + " frames total"_s);
      reader.close();
   }
};
} // namespace com::example::video::decode

SRISHTI_MAIN(com::example::video::decode::VideoReadDemo)
