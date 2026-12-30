// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the provider that adds the invented "TONE" sound format to everything that reads audio; implementation.
#include "com/example/ui/graphics/ToneProvider.hpp"

#include "com/example/ui/graphics/InventedFormats.hpp"
#include "com/example/ui/graphics/ToneMedia.hpp"

namespace com::example::ui::graphics {

String ToneProvider::name() const {
   return("tone-audio"_s);
}

Array<AudioCodecCapabilities> ToneProvider::capabilities() const {
   return(Array<AudioCodecCapabilities>());   // the framework has no constant for this format
}

sbool ToneProvider::recognizes(const Array<subyte>& header) {
   return(InventedFormats::startsWith(header, "TONE"_s));
}

SafePointer<AudioMedia> ToneProvider::open(InputStream&) {
   return(SafePointer<AudioMedia>(SafePointer<ToneMedia>::create()));
}
} // namespace com::example::ui::graphics
