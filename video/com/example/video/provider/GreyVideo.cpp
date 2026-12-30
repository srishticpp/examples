/*
 * One open file of the invented grey video format.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/video/provider/GreyVideo.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/video/FrameRate.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoCodec.hpp"
#include "com/srishticpp/video/VideoContainer.hpp"
#include "com/srishticpp/video/VideoDecodeException.hpp"
#include "com/srishticpp/video/VideoFrame.hpp"
#include "com/srishticpp/video/VideoPixelFormat.hpp"
#include "com/srishticpp/video/VideoTime.hpp"
#include "com/srishticpp/video/VideoTrack.hpp"

using namespace com::srishticpp::video;

namespace com::example::video::provider {

const sint GreyVideo::HEADER_BYTES = 8_si;

struct GreyVideo::Data {
   explicit Data(const VideoMediaInput& input)
      : dInput(input) {
   }

   VideoMediaInput dInput;
   sint            dWidth { 0_si };
   sint            dHeight { 0_si };
   sint            dFrames { 0_si };
   sint            dFps { 0_si };
   sint            dNext { 0_si };
};

GreyVideo::GreyVideo(VideoMediaInput input)
   : mData(SafePointer<Data>::create(input)) {
   const Array<subyte> header = readBytes(mData->dInput, HEADER_BYTES);

   if (header.length() < HEADER_BYTES) {
      throw VideoDecodeException("Truncated grey video: the header is incomplete"_s);
   }
   mData->dWidth  = static_cast<sint>(header[4_si]);
   mData->dHeight = static_cast<sint>(header[5_si]);
   mData->dFrames = static_cast<sint>(header[6_si]);
   mData->dFps    = static_cast<sint>(header[7_si]);
}

GreyVideo::~GreyVideo() = default;

VideoMetadata GreyVideo::metadata() {
   const Data& state = mData.get();
   const slong fps   = static_cast<slong>(state.dFps);

   return(VideoMetadata::Builder().container(VideoContainer::UNKNOWN)
          .duration(Duration::ofMillis(static_cast<slong>(state.dFrames) * 1000_sl / fps))
          .addVideoTrack(VideoTrack::Builder().index(0_si).codec(VideoCodec::UNKNOWN)
                         .codedSize(state.dWidth, state.dHeight)
                         .frameRate(FrameRate(fps, 1_sl))
                         .pixelFormat(VideoPixelFormat::GRAY8)
                         .timeBase(TimeBase(1_sl, fps)).build())
          .build());
}

// Called whenever the framework needs more.
sbool GreyVideo::decodeNext(VideoMediaSink& sink) {
   Data& state = mData.get();

   if (state.dNext >= state.dFrames) {
      return(false);
   }
   const Array<subyte> pixels = readBytes(state.dInput, state.dWidth * state.dHeight);

   if (pixels.length() < state.dWidth * state.dHeight) {
      throw VideoDecodeException(String::format("Truncated grey video: a frame is incomplete [frame={}]"_s,
                                                state.dNext));
   }
   const TimeBase perFrame(1_sl, static_cast<slong>(state.dFps));

   sink.addVideoFrame(VideoFrame::Builder().size(state.dWidth, state.dHeight).pixelFormat(VideoPixelFormat::GRAY8)
                      .presentationTime(VideoTime(static_cast<slong>(state.dNext), perFrame))
                      .plane(0_si, pixels, state.dWidth).build());
   ++state.dNext;
   return(true);
}

sbool GreyVideo::isSeekable() const {
   return(mData->dInput.isSeekable());
}

// A provider that can only reach key frames lands on the one before; the
// framework decodes forward and drops what comes before the position asked for.
void GreyVideo::seek(const Duration& position, sunused const SeekMode& mode) {
   Data& state = mData.get();

   state.dNext = static_cast<sint>(position.toMillis() * static_cast<slong>(state.dFps) / 1000_sl);
   const slong frameBytes = static_cast<slong>(state.dWidth * state.dHeight);

   state.dInput.seekTo(static_cast<slong>(HEADER_BYTES) + static_cast<slong>(state.dNext) * frameBytes);
}

void GreyVideo::close() {
   // Nothing to release: the framework closes the input. A real decoder frees its context here.
}

Array<subyte> GreyVideo::readBytes(VideoMediaInput& input, sint count) {
   DynamicArray<subyte> bytes(count);

   while (bytes.size() < count) {
      const Array<subyte> piece = input.read(count - bytes.size());

      if (piece.isEmpty()) {
         break;
      }
      bytes.addAll(piece.begin(), piece.length());
   }
   return(bytes.releaseAsArray());
}
} // namespace com::example::video::provider
