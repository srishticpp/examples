// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Devices: list the output and input endpoints the backend reports.
 *
 * Part of the Srishti Audio examples. Codec and device support is
 * capability-based, not universally guaranteed: query AudioIO::canRead/
 * canWrite and AudioSystem device availability, which vary by platform.
 */
#include "com/srishticpp/audio/AudioApi.hpp"
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::audio;
using namespace com::srishticpp::lang;

namespace com::example::audio::capabilities {

class DevicesDemo {
public:
   static void main(sunused const Array<String>& args) {
      printSection("Output devices"_s, AudioSystem::outputDevices());
      printSection("Input devices"_s, AudioSystem::inputDevices());
   }

private:
   static void printSection(const String& title,
                            const Array<AudioDevice>& devices) {
      System::out.formatln("{} ({})"_s, title, devices.length());
      for (sint i = 0_si; i < devices.length(); ++i) {
         const AudioDevice device = devices[i];
         String            line   = String::format("  {}  {}"_s, device.id(), device.name());

         if (device.isDefault()) {
            line = line + "  [default]"_s;
         }
         System::out.println(line);
      }
   }
};
} // namespace com::example::audio::capabilities

SRISHTI_MAIN(com::example::audio::capabilities::DevicesDemo)
