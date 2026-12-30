// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Provider: teaching the framework to read a sound format of your own.
 *
 * Part of the Srishti Audio examples. The format here is invented and small
 * enough to read at a glance. A provider for AAC has the same parts, and calls
 * the decoder the application ships from decodeNext() instead of scaling bytes.
 *
 *    offset  size  meaning
 *    0       4     the letters "SGA1"
 *    4       2     sample rate, big-endian
 *    6       1     channels, 1 or 2
 *    7       ...   signed 8-bit samples, interleaved, to the end of the file
 *
 * Once registered the format is read by AudioIO, AudioDecoder and
 * AudioStreamPlayer with no other code, and the Audio it decodes plays through
 * AudioPlayer like any other.
 */
#include "com/example/audio/provider/ByteSoundProvider.hpp"

#include "com/srishticpp/audio/AudioDecoder.hpp"
#include "com/srishticpp/audio/AudioIO.hpp"
#include "com/srishticpp/audio/UnsupportedAudioFormatException.hpp"
#include "com/srishticpp/audio/spi/AudioMediaProvider.hpp"
#include "com/srishticpp/io/File.hpp"
#include "com/srishticpp/io/FileOutputStream.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Math.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::audio::spi;
using namespace com::srishticpp::lang;
using com::srishticpp::io::File;
using com::srishticpp::io::FileOutputStream;
using com::srishticpp::time::Duration;

namespace com::example::audio::provider {

class CustomAudioFormatDemo {
public:
   static void main(const Array<String>&) {
      const File file = writeSampleFile();

      try {
         (void)AudioIO::read(file);
      } catch (const UnsupportedAudioFormatException& failure) {
         System::out.println("Before registering: "_s + failure.getMessage());
      }

      // The one line that matters to the rest of the application. Do it once, at startup.
      AudioIO::registerMediaProvider(SafePointer<AudioMediaProvider>(SafePointer<ByteSoundProvider>::create()));

      const AudioInfo info = AudioIO::probe(file);

      System::out.formatln("Probed: {} Hz, {} channel(s)"_s, info.sampleRate().get(),
                           info.channelCount().get());

      const Audio sound = AudioIO::read(file);

      System::out.formatln("Read {} frames, {} ms"_s, sound.frameCount(), sound.duration().toMillis());

      // Seeking needs nothing from the provider: the file is decoded forward to the position asked for.
      AudioDecoder decoder = AudioDecoder::open(file);

      (void)decoder.seek(Duration::ofMillis(100_sl));
      System::out.formatln("Sought to {} ms"_s, decoder.position().toMillis());
      System::out.formatln("Then read {} frames"_s, decoder.readFrames(500_sl).get().frameCount());
      decoder.close();

      // AudioPlayer player(sound); player.play();   // plays through the default output device

      AudioIO::unregisterMediaProvider("byte-sound"_s);
      file.deleteFile();
   }

private:
   /** @brief Writes a file of the format: a quarter of a second of a 440 Hz tone at 8 kHz. */
   static File writeSampleFile() {
      const File           file = File::createTempFile("sample"_s, ".sga"_s);
      DynamicArray<subyte> bytes;

      bytes.addAll("SGA1"_s.getBytes().begin(), 4_si);
      bytes.add(static_cast<subyte>(8000_si >> 8_si));
      bytes.add(static_cast<subyte>(8000_si & 0xFF_si));
      bytes.add(1_sub);
      for (sint i = 0_si; i < 2000_si; ++i) {
         const sdouble sample = Math::sin(2.0_sd * Math::PI * 440.0_sd * static_cast<sdouble>(i) / 8000.0_sd);

         bytes.add(static_cast<subyte>(static_cast<sbyte>(sample * 100.0_sd)));
      }
      FileOutputStream out(file);

      out.write(bytes.releaseAsArray());
      out.close();
      return(file);
   }
};
} // namespace com::example::audio::provider

SRISHTI_MAIN(com::example::audio::provider::CustomAudioFormatDemo)
