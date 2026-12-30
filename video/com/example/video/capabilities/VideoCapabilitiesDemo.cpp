// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Capabilities: what this runtime's video stack supports.
 *
 * Part of the Srishti Video examples. Codec and container support is
 * capability-based, not universally guaranteed: query
 * VideoCapabilities::current() instead of assuming a platform.
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/video/VideoCapabilities.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;

namespace com::example::video::capabilities {

class VideoCapabilitiesDemo {
public:
   static void main(const Array<String>&) {
      const VideoCapabilities caps = VideoCapabilities::current();

      System::out.println(caps.report());
      System::out.println(""_s);
      System::out.println("H.264 decode: "_s +
                          String::valueOf(caps.canDecode(
                                             VideoCodec::H264)));
      System::out.println("AVI writable: "_s +
                          String::valueOf(caps.canWrite(
                                             VideoContainer::AVI)));
   }
};
} // namespace com::example::video::capabilities

SRISHTI_MAIN(com::example::video::capabilities::VideoCapabilitiesDemo)
