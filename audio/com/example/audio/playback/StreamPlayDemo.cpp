// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Stream play: play a file by streaming from disk (no full decode).
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Thread.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;

namespace com::example::audio::playback {

class StreamPlayDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: audio_stream_play <file>"_s);
         return;
      }
      if (!AudioSystem::outputDevices().length()) {
         System::err.println("no output device available"_s);
         return;
      }
      AudioStreamPlayer player;

      player.setSource(File(args[0_si]));
      player.prepare();
      player.play();
      System::out.println("streaming..."_s);
      while (player.state().equals(AudioStreamPlayerState::PLAYING)) {
         Thread::sleep(50_sl);
      }
      player.close();
      System::out.println("done"_s);
   }
};
} // namespace com::example::audio::playback

SRISHTI_MAIN(com::example::audio::playback::StreamPlayDemo)
