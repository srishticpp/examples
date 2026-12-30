// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Engine: build a small node graph and render it offline to a file.
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;

namespace com::example::audio::engine {

class EngineDemo {
public:
   static void main(const Array<String>& args) {
      const String path = (args.length() > 0_si) ? args[0_si]
                                                  : "engine.wav"_s;
      // A player node -> gain node -> mixer, rendered faster than real time.
      AudioEngine     engine(48000_si, AudioChannelLayout::stereo(), 512_si);
      AudioPlayerNode player(tone());
      AudioGainNode   gain(-6.0_sd);
      AudioMixerNode  mixer;

      engine.connect(player, gain);
      engine.connect(gain, mixer);
      engine.prepare();

      Audio rendered = engine.renderOffline(48000_sl);

      AudioIO::write(rendered, File(path),
                     AudioWriteOptions().fileFormat(AudioFileFormat::WAVE));
      System::out.formatln("rendered {} to {}"_s, rendered.duration().toString(), path);
   }

private:
   static Audio tone() {
      const sint           frames = 48000_si;
      AudioBuilder         builder(48000_si, AudioChannelLayout::stereo());
      DynamicArray<sfloat> samples(frames * 2_si);

      for (sint i = 0_si; i < frames; ++i) {
         const sfloat value = static_cast<sfloat>(
            0.5 * Math::sin(2.0 * 3.14159265358979 * 220.0 * i / 48000.0));

         samples.add(value);
         samples.add(value);
      }
      builder.appendInterleaved(samples.releaseAsArray());
      return(builder.take());
   }
};
} // namespace com::example::audio::engine

SRISHTI_MAIN(com::example::audio::engine::EngineDemo)
