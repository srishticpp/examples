// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Read: decode a file into an immutable Audio value and print its shape.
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

namespace com::example::audio::decode {

class ReadDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: audio_read <file>"_s);
         return;
      }
      Audio audio = AudioIO::read(File(args[0_si]));

      System::out.println("frames:   "_s + String::valueOf(audio.frameCount()));
      System::out.println("rate:     "_s + String::valueOf(audio.sampleRate()));
      System::out.println("channels: "_s + String::valueOf(audio.channelCount()));
      System::out.println("duration: "_s + audio.duration().toString());
   }
};
} // namespace com::example::audio::decode

SRISHTI_MAIN(com::example::audio::decode::ReadDemo)
