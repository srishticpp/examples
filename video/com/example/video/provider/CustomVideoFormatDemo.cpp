// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Provider: teaching the framework to read a video format of your own.
 *
 * Part of the Srishti Video examples. The format here is invented and small
 * enough to read at a glance, so what is on show is the shape of a provider.
 * A provider for MP4 has the same three parts, and calls the decoder the
 * application ships from decodeNext() instead of reading grey bytes.
 *
 *    offset  size  meaning
 *    0       4     the letters "SGV1"
 *    4       1     width
 *    5       1     height
 *    6       1     frame count
 *    7       1     frames per second
 *    8       ...   each frame: width * height grey bytes
 *
 * Once registered the format works everywhere video is read, the ui module's
 * VideoView included, with no other code.
 */
#include "com/example/video/provider/GreyVideoProvider.hpp"

#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/FileOutputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoCapabilities.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoDecodeException.hpp"
#include "com/srishticpp/video/VideoFormat.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoMetadata.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoReader.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/spi/VideoMediaProvider.hpp"

using namespace com::srishticpp::lang;
using namespace com::srishticpp::video;
using namespace com::srishticpp::video::spi;
using com::srishticpp::io::File;
using com::srishticpp::io::FileOutputStream;
using com::srishticpp::time::Duration;

namespace com::example::video::provider {

class CustomVideoFormatDemo {
public:
   static void main(const Array<String>&) {
      const File file = writeSampleFile();

      System::out.println("Before registering, canRead: "_s + String::valueOf(VideoIO::canRead(file)));

      // The one line that matters to the rest of the application. Do it once, at startup.
      VideoIO::registerMediaProvider(SafePointer<VideoMediaProvider>(SafePointer<GreyVideoProvider>::create()));

      System::out.println("After registering, canRead:  "_s + String::valueOf(VideoIO::canRead(file)));
      System::out.println(""_s);
      System::out.println(VideoCapabilities::current().report());
      System::out.println(""_s);

      const VideoMetadata metadata = VideoIO::probe(file);

      System::out.formatln("Probed: {}x{}, {} ms"_s, metadata.videoTracks().get(0_si).codedWidth(),
                           metadata.videoTracks().get(0_si).codedHeight(),
                           metadata.duration().toMillis());

      VideoReader reader = VideoIO::open(file);
      sint        count  = 0_si;

      for (Optional<VideoFrame> frame = reader.readVideoFrame(); frame.isPresent(); frame = reader.readVideoFrame()) {
         System::out.formatln("Frame at {} ms, shade {}"_s,
                              frame.get().presentationTime().toDuration().toMillis(),
                              shadeOf(frame.get()));
         ++count;
      }
      System::out.formatln("Read {} frames"_s, count);

      reader.seek(Duration::ofMillis(1200_sl), SeekMode::EXACT);
      const VideoFrame sought = reader.readVideoFrame().get();

      System::out.formatln("Sought to 1200 ms, got {} ms, shade {}"_s,
                           sought.presentationTime().toDuration().toMillis(), shadeOf(sought));
      reader.close();

      VideoIO::unregisterMediaProvider("grey-video"_s);
      file.deleteFile();
   }

private:
   /** @brief Writes a file of the format: ten 4x2 frames, each one shade lighter than the last. */
   static File writeSampleFile() {
      const File           file = File::createTempFile("sample"_s, ".sgv"_s);
      DynamicArray<subyte> bytes;

      bytes.addAll("SGV1"_s.getBytes().begin(), 4_si);
      bytes.add(4_sub);    // width
      bytes.add(2_sub);    // height
      bytes.add(10_sub);   // frame count
      bytes.add(5_sub);    // frames per second
      for (sint frame = 0_si; frame < 10_si; ++frame) {
         for (sint pixel = 0_si; pixel < 8_si; ++pixel) {
            bytes.add(static_cast<subyte>(frame * 20_si));
         }
      }
      FileOutputStream out(file);

      out.write(bytes.releaseAsArray());
      out.close();
      return(file);
   }

   static sint shadeOf(const VideoFrame& frame) {
      return(static_cast<sint>(frame.planeData(0_si)[0_si]));
   }
};
} // namespace com::example::video::provider

SRISHTI_MAIN(com::example::video::provider::CustomVideoFormatDemo)
