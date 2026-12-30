// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Async: queue reads on a worker thread, collect futures in order.
 *
 * Part of the Srishti Video examples. AsyncVideoReader preserves the
 * reader's sequential contract while decode work leaves the caller's
 * thread.
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/AsyncVideoReader.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoSource.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::decode {

class VideoAsyncReadDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: video_async_read <file>"_s);
         return;
      }
      AsyncVideoReader reader =
         AsyncVideoReader::open(VideoSource::fromPath(args[0_si]));

      // Queue several reads before touching any result.
      auto first  = reader.readVideoFrame();
      auto second = reader.readVideoFrame();
      auto third  = reader.readVideoFrame();

      slong shown = 0_sl;

      Array<Future<Optional<VideoFrame> > > futures =
         Array<Future<Optional<VideoFrame> > >::of(first, second, third);

      for (sint index = 0; index < futures.length(); ++index) {
         Optional<VideoFrame> frame = futures[index].get();

         if (frame.isPresent()) {
            System::out.formatln(
               "frame pts={}ms"_s, frame.get().presentationTime()
               .toDuration().toMillis());
            ++shown;
         }
      }
      System::out.println(String::valueOf(shown) +
                          " frames decoded off-thread"_s);
      reader.close();
   }
};
} // namespace com::example::video::decode

SRISHTI_MAIN(com::example::video::decode::VideoAsyncReadDemo)
