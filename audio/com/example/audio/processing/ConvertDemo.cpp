// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Convert: decode any supported file and re-encode it to FLAC.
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

namespace com::example::audio::processing {

class ConvertDemo {
public:
   static void main(const Array<String>& args) {
      if (args.length() < 2_si) {
         System::err.println("usage: audio_convert <in> <out.flac>"_s);
         return;
      }
      if (!AudioIO::canWrite(AudioFileFormat::FLAC)) {
         System::err.println("this build cannot write FLAC"_s);
         return;
      }
      Audio audio = AudioIO::read(File(args[0_si]));

      AudioIO::write(audio, File(args[1_si]),
                     AudioWriteOptions().fileFormat(AudioFileFormat::FLAC));
      System::out.formatln("converted {} -> {}"_s, args[0_si], args[1_si]);
   }
};
} // namespace com::example::audio::processing

SRISHTI_MAIN(com::example::audio::processing::ConvertDemo)
