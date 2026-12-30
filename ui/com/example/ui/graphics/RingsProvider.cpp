// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the provider that adds the invented ".rings" video format to everything that reads video; implementation.
#include "com/example/ui/graphics/RingsProvider.hpp"

#include "com/example/ui/graphics/InventedFormats.hpp"
#include "com/example/ui/graphics/RingsMedia.hpp"

namespace com::example::ui::graphics {

String RingsProvider::name() const {
   return("rings-video"_s);
}

ArrayList<VideoFormat> RingsProvider::formats() const {
   ArrayList<String>      extensions;
   ArrayList<VideoFormat> all;

   extensions.add("rings"_s);
   all.add(VideoFormat(VideoContainer::UNKNOWN, extensions, ArrayList<String>(), true, false));
   return(all);
}

sbool RingsProvider::recognizes(VideoMediaInput input) {
   return(InventedFormats::startsWith(input.read(5_si), "RINGS"_s));
}

SafePointer<VideoMedia> RingsProvider::open(VideoMediaInput) {
   return(SafePointer<VideoMedia>(SafePointer<RingsMedia>::create()));
}
} // namespace com::example::ui::graphics
