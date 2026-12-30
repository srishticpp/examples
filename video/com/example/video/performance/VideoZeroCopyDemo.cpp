// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Zero copy: adopt caller-owned arrays and read planes without copies.
 *
 * Part of the Srishti Video examples. Array copies share storage, so
 * sharePlane() adopts bytes with zero copy — stop mutating the source
 * after build() — and planeView() reads them back the same way.
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoTime.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::performance {

class VideoZeroCopyDemo {
public:
   static void main(const Array<String>&) {
      const sint           width  = 64_si;
      const sint           height = 64_si;
      DynamicArray<subyte> pixelsBuffer(width * height);

      for (sint i = 0_si; i < (width * height); ++i) {
         pixelsBuffer.add(static_cast<subyte>(i));
      }
      Array<subyte>    pixels = pixelsBuffer.releaseAsArray();
      const VideoFrame frame  =
         VideoFrame::Builder()
         .size(width, height)
         .pixelFormat(VideoPixelFormat::GRAY8)
         .sharePlane(0_si, pixels, width)      // adopted, not copied
         .presentationTime(VideoTime(0_sl, TimeBase(1_sl, 30_sl)))
         .build();

      const Array<subyte> view = frame.planeView(0_si);   // no copy

      System::out.println("shared buffers: "_s +
                          String::valueOf(view.begin() ==
                                          pixels.begin()));
      System::out.println("snapshot differs: "_s +
                          String::valueOf(frame.planeData(0_si)
                                          .begin() != pixels.begin()));
   }
};
} // namespace com::example::video::performance

SRISHTI_MAIN(com::example::video::performance::VideoZeroCopyDemo)
