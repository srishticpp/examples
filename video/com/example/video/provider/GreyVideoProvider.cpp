/*
 * Registers the invented grey video format with VideoIO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/video/provider/GreyVideoProvider.hpp"
#include "com/example/video/provider/GreyVideo.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"

using com::srishticpp::video::VideoContainer;

namespace com::example::video::provider {

String GreyVideoProvider::name() const {
   return("grey-video"_s);
}

// The framework has no constant for this format, so it is UNKNOWN.
ArrayList<VideoFormat> GreyVideoProvider::formats() const {
   ArrayList<String>      extensions;
   ArrayList<String>      mimeTypes;
   ArrayList<VideoFormat> all;

   extensions.add("sgv"_s);
   mimeTypes.add("video/x-grey"_s);
   all.add(VideoFormat(VideoContainer::UNKNOWN, extensions, mimeTypes, true, false));
   return(all);
}

sbool GreyVideoProvider::recognizes(VideoMediaInput input) {
   const Array<subyte> magic = GreyVideo::readBytes(input, 4_si);

   return(magic.length() == 4_si && magic[0_si] == 0x53_sub && magic[1_si] == 0x47_sub &&
          magic[2_si] == 0x56_sub && magic[3_si] == 0x31_sub);
}

SafePointer<VideoMedia> GreyVideoProvider::open(VideoMediaInput input) {
   return(SafePointer<VideoMedia>(SafePointer<GreyVideo>::create(input)));
}
} // namespace com::example::video::provider
