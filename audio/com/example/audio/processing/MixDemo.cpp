// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Mix: sum two files into one, each at a chosen gain.
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::time::Duration;

namespace com::example::audio::processing {

class MixDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 3_si) {
         System::err.println("usage: audio_mix <a> <b> <out>"_s);
         return;
      }
      DynamicArray<AudioMixInput> inputsBuffer(2_si);

      // Each source at -3 dB (offset 0, centered) so the sum stays in range.
      inputsBuffer.add(AudioMixInput(AudioIO::read(File(args[0_si])),
                                     Duration::ofMillis(0_sl), -3.0_sd));
      inputsBuffer.add(AudioMixInput(AudioIO::read(File(args[1_si])),
                                     Duration::ofMillis(0_sl), -3.0_sd));
      Array<AudioMixInput> inputs = inputsBuffer.releaseAsArray();

      Audio mixed = AudioProcessor::mix(inputs);

      AudioIO::write(mixed, File(args[2_si]),
                     AudioWriteOptions().fileFormat(AudioFileFormat::WAVE));
      System::out.formatln("mixed {} frames"_s, mixed.frameCount());
   }
};
} // namespace com::example::audio::processing

SRISHTI_MAIN(com::example::audio::processing::MixDemo)
