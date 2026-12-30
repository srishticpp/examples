// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Trim: keep a time range of a file and write it back out.
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Long.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::time::Duration;

namespace com::example::audio::processing {

class TrimDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println("usage: audio_trim <in> <out> [startMs] [durationMs]"_s);
         return;
      }
      const slong startMs = (args.length() >= 3_si)
                                  ? Long::parseLong(args[2_si]) : 0_sl;
      const slong durationMs = (args.length() >= 4_si)
                                  ? Long::parseLong(args[3_si]) : 1000_sl;
      Audio audio   = AudioIO::read(File(args[0_si]));
      Audio trimmed = AudioProcessor::trim(audio,
                                           Duration::ofMillis(startMs),
                                           Duration::ofMillis(durationMs));

      AudioIO::write(trimmed, File(args[1_si]),
                     AudioWriteOptions().fileFormat(AudioFileFormat::WAVE));
      System::out.println("trimmed to "_s + trimmed.duration().toString());
   }
};
} // namespace com::example::audio::processing

SRISHTI_MAIN(com::example::audio::processing::TrimDemo)
