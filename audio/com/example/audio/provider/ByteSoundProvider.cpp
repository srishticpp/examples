/*
 * Registers the invented byte sound format with AudioIO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/audio/provider/ByteSoundProvider.hpp"
#include "com/example/audio/provider/ByteSound.hpp"

namespace com::example::audio::provider {

String ByteSoundProvider::name() const {
   return("byte-sound"_s);
}

Array<AudioCodecCapabilities> ByteSoundProvider::capabilities() const {
   return(Array<AudioCodecCapabilities>());
}

sbool ByteSoundProvider::recognizes(const Array<subyte>& header) {
   return(header.length() >= 4_si && header[0_si] == 0x53_sub && header[1_si] == 0x47_sub &&
          header[2_si] == 0x41_sub && header[3_si] == 0x31_sub);
}

SafePointer<AudioMedia> ByteSoundProvider::open(InputStream& input) {
   return(SafePointer<AudioMedia>(SafePointer<ByteSound>::create(input)));
}
} // namespace com::example::audio::provider
