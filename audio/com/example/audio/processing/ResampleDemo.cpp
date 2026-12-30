// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Resample: change the sample rate of a file.
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;

namespace com::example::audio::processing {

class ResampleDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println("usage: audio_resample <in> <out> [rate]"_s);
         return;
      }
      const sint rate = (args.length() >= 3_si)
                           ? Integer::parseInt(args[2_si]) : 44100_si;
      Audio audio     = AudioIO::read(File(args[0_si]));
      Audio resampled = AudioProcessor::resample(audio, rate);

      AudioIO::write(resampled, File(args[1_si]),
                     AudioWriteOptions().fileFormat(AudioFileFormat::WAVE));
      System::out.formatln("resampled {} -> {} Hz"_s, audio.sampleRate(), resampled.sampleRate());
   }
};
} // namespace com::example::audio::processing

SRISHTI_MAIN(com::example::audio::processing::ResampleDemo)
