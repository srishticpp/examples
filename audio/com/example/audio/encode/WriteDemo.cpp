// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Write: synthesize a tone and encode it to a WAV file.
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

namespace com::example::audio::encode {

class WriteDemo {
public:
   static void main(const Array<String>& args) {
      const String path = (args.length() > 0_si) ? args[0_si]
                                                  : "tone.wav"_s;
      const sint           frames = 48000_si; // one second
      AudioBuilder         builder(48000_si, AudioChannelLayout::stereo());
      DynamicArray<sfloat> samples(frames * 2_si);

      for (sint i = 0_si; i < frames; ++i) {
         const sfloat value = static_cast<sfloat>(
            0.3 * Math::sin(2.0 * 3.14159265358979 * 440.0 * i / 48000.0));

         samples.add(value);
         samples.add(value);
      }
      builder.appendInterleaved(samples.releaseAsArray());

      Audio tone = builder.take();

      AudioIO::write(tone, File(path), AudioWriteOptions()
                     .fileFormat(AudioFileFormat::WAVE)
                     .metadata(AudioMetadata::Builder()
                               .title("Example Tone"_s)
                               .artist("Srishti Audio"_s)
                               .build()));
      System::out.println("wrote "_s + path);
   }
};
} // namespace com::example::audio::encode

SRISHTI_MAIN(com::example::audio::encode::WriteDemo)
