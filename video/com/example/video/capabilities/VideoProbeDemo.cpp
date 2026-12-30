// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Probe: read a container's header without decoding any media.
 *
 * Part of the Srishti Video examples. Codec and container support is
 * capability-based; probing throws UnsupportedVideoFormatException when no
 * registered backend recognizes the bytes, and IOException when the file
 * could not be reached at all (missing, a directory, permission denied).
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/VideoIO.hpp"
#include "com/srishticpp/video/VideoMetadata.hpp"
#include "com/srishticpp/video/VideoTrack.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::capabilities {

class VideoProbeDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: video_probe <file>"_s);
         return;
      }
      const VideoMetadata metadata = VideoIO::probe(args[0_si]);

      System::out.println("container: "_s +
                          metadata.container().name());
      System::out.formatln("duration:  {}ms"_s, metadata.duration()
                           .toMillis());
      for (sint i = 0_si; i < metadata.videoTracks().size(); ++i) {
         const VideoTrack track = metadata.videoTracks().get(i);

         System::out.formatln(
            "video:     {} {}x{}"_s,
            track.codec().name(), track.codedWidth(), track.codedHeight());
      }
      for (sint i = 0_si; i < metadata.audioTracks().size(); ++i) {
         System::out.println("audio:     "_s +
                             metadata.audioTracks().get(i).codec()
                             .name());
      }
   }
};
} // namespace com::example::video::capabilities

SRISHTI_MAIN(com::example::video::capabilities::VideoProbeDemo)
