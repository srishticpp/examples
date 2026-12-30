// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the tune and the file signatures of the invented media formats.
#include "com/example/ui/graphics/InventedFormats.hpp"

#include "com/srishticpp/lang/Math.hpp"

namespace com::example::ui::graphics {

const sint InventedFormats::WIDTH            = 320_si;
const sint InventedFormats::HEIGHT           = 180_si;
const sint InventedFormats::FRAMES           = 144_si;
const sint InventedFormats::FPS              = 24_si;
const sint InventedFormats::SAMPLE_RATE      = 48000_si;
const sint InventedFormats::SAMPLES_PER_SHOT = 48000_si / 24_si;

sfloat InventedFormats::tuneAt(sdouble time) {
   const sdouble beat  = time * 3.0_sd;
   const sint    step  = (static_cast<sint>(Math::floor(beat)) * 5_si) % 12_si;
   const sdouble pitch = 330.0_sd * Math::pow(2.0_sd, static_cast<sdouble>(step) / 12.0_sd);

   return(static_cast<sfloat>(0.3_sd * Math::exp(-3.0_sd * (beat - Math::floor(beat))) *
                              Math::sin(2.0_sd * Math::PI * pitch * time)));
}

sbool InventedFormats::startsWith(const Array<subyte>& bytes, const String& magic) {
   const Array<subyte> wanted = magic.getBytes();

   if (bytes.length() < wanted.length()) {
      return(false);
   }
   for (sint i = 0_si; i < wanted.length(); ++i) {
      if (bytes[i] != wanted[i]) {
         return(false);
      }
   }
   return(true);
}
} // namespace com::example::ui::graphics
