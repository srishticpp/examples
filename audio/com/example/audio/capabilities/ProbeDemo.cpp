// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Probe: read a file header without decoding the audio.
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;

namespace com::example::audio::capabilities {

class ProbeDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: audio_probe <file>"_s);
         return;
      }
      AudioInfo info = AudioIO::probe(File(args[0_si]));

      System::out.println("container: "_s + info.fileFormat().name());
      System::out.println("codec:     "_s + info.codec().name());
      System::out.println("lossless:  "_s + String::valueOf(info.lossless()));
      if (info.sampleRate().isPresent()) {
         System::out.println("rate:      "_s + String::valueOf(info.sampleRate().get()));
      }
      if (info.channelCount().isPresent()) {
         System::out.println("channels:  "_s + String::valueOf(info.channelCount().get()));
      }
      if (info.frameCount().isPresent()) {
         System::out.println("frames:    "_s + String::valueOf(info.frameCount().get()));
      } else {
         System::out.println("frames:    (unknown before decode)"_s);
      }
   }
};
} // namespace com::example::audio::capabilities

SRISHTI_MAIN(com::example::audio::capabilities::ProbeDemo)
