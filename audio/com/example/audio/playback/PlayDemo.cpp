// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Play: decode a whole file and play it through the default device.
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

class PlayDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() == 0_si) {
         System::err.println("usage: audio_play <file>"_s);
         return;
      }
      if (!AudioSystem::outputDevices().length()) {
         System::err.println("no output device available"_s);
         return;
      }
      Audio       audio = AudioIO::read(File(args[0_si]));
      AudioPlayer player(audio);

      System::out.println("playing "_s + audio.duration().toString() + "..."_s);
      player.play();
      while (player.state().equals(AudioPlaybackState::PLAYING)) {
         Thread::sleep(50_sl);
      }
      player.stop();
      System::out.println("done"_s);
   }
};
} // namespace com::example::audio::playback

SRISHTI_MAIN(com::example::audio::playback::PlayDemo)
