// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Sync: drive presentation decisions from a manual clock.
 *
 * Part of the Srishti Video examples. MediaSynchronizer answers what a
 * render loop should do with each frame: DISPLAY, DELAY, DROP, or
 * DUPLICATE. A manual clock makes the walk deterministic.
 */
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/video/MediaClock.hpp"
#include "com/srishticpp/video/MediaSynchronizer.hpp"
#include "com/srishticpp/video/SyncDecision.hpp"
#include "com/srishticpp/video/TimeBase.hpp"
#include "com/srishticpp/video/VideoTime.hpp"

using namespace com::srishticpp::video;
using namespace com::srishticpp::lang;
using com::srishticpp::time::Duration;

namespace com::example::video::pipeline {

class VideoSyncDemo {
public:
   static void main(const Array<String>&) {
      MediaClock        clock = MediaClock::manual();
      MediaSynchronizer sync(clock);

      // Frames every 33ms; the clock advances unevenly.
      const slong clockSteps[4] = { 0_sl, 40_sl, 30_sl, 120_sl };
      slong       framePts      = 0_sl;

      for (sint step = 0_si; step < 4_si; ++step) {
         clock.advance(Duration::ofMillis(clockSteps[step]));
         const VideoTime    pts(framePts, TimeBase(1_sl, 1000_sl));
         const SyncDecision decision = sync.evaluate(pts);

         System::out.formatln(
            "clock={}ms frame={}ms -> {}"_s, clock.position().toMillis(), framePts, decision.name());
         if (!decision.equals(SyncDecision::DELAY)) {
            framePts += 33_sl;
         }
      }
      System::out.formatln(
         "displayed={} dropped={}"_s, sync.displayedCount(), sync.droppedCount());
   }
};
} // namespace com::example::video::pipeline

SRISHTI_MAIN(com::example::video::pipeline::VideoSyncDemo)
