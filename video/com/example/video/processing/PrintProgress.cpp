/*
 * Progress listener VideoConvertDemo prints percentages with.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/video/processing/PrintProgress.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::video::processing {

void PrintProgress::onProgress(sdouble progress, sunused const VideoTime& position) {
   if (progress >= 0.0_sd) {
      System::out.formatln("  {}%"_s, static_cast<sint>(progress * 100.0_sd));
   }
}
} // namespace com::example::video::processing
