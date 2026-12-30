// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / time: instants on the UTC timeline.
//
// Instant mirrors java.time.Instant -- a single point on the UTC timeline. This
// demo reads the current instant and a fixed epoch instant, then derives a
// later instant by adding a Duration. The "now" values vary run-to-run, so they
// are printed as labels rather than compared to hardcoded numbers.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"
#include "com/srishticpp/time/Instant.hpp"

using namespace com::srishticpp::time;
// lang namespace: String, System and the primitive types/literals.
using namespace com::srishticpp::lang;

namespace com::example::time {

class InstantDemo {
public:
   static void main(sunused const Array<String>& args) {
      // The current point on the UTC timeline (varies every run).
      Instant now = Instant::now();

      System::out.println("now epoch ms   = "_s
                          + String::valueOf(now.toEpochMillis()));

      // The Unix epoch is a fixed, deterministic instant: 0 ms.
      Instant epoch = Instant::ofEpochMillis(0_sl);
      System::out.println("epoch ms       = "_s
                          + String::valueOf(epoch.toEpochMillis()));

      // Adding a Duration yields a later instant (still deterministic from epoch).
      Instant later = epoch.plus(Duration::ofSeconds(90_sl));
      System::out.println("epoch + 90s ms = "_s
                          + String::valueOf(later.toEpochMillis()));
   }
};
} // namespace com::example::time

SRISHTI_MAIN(com::example::time::InstantDemo)
