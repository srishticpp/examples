// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Record: capture a few seconds from the default input to a file.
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

namespace com::example::audio::capture {

class RecordDemo {
public:
   static void main(const Array<String>& args) {
      const String path = (args.length() > 0_si) ? args[0_si]
                                                  : "capture.wav"_s;

      // The recorder captures from the default input, and a machine can list input devices while none is the
      // default (a Mac mini, whose only inputs are virtual adapters), so ask for the default itself.
      try {
         const AudioDevice input = AudioSystem::defaultInputDevice();

         System::out.formatln("default input: {}"_s, input.name());
      } catch (const AudioDeviceException& e) {
         System::err.formatln("no default input device available: {}"_s, e.getMessage());
         return;
      }
      AudioRecorder recorder;

      recorder.start();
      System::out.println("recording 3 s..."_s);
      Thread::sleep(3000_sl);

      Audio captured = recorder.stop();

      AudioIO::write(captured, File(path),
                     AudioWriteOptions().fileFormat(AudioFileFormat::WAVE));
      System::out.formatln("wrote {} ({})"_s, path, captured.duration().toString());
   }
};
} // namespace com::example::audio::capture

SRISHTI_MAIN(com::example::audio::capture::RecordDemo)
