// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / time: amounts of elapsed time.
//
// Duration mirrors java.time.Duration -- a length of time independent of any
// point on the timeline. It is built from a unit factory and converts cleanly
// between units. The demo composes two durations and prints fixed conversions.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Duration.hpp"

using com::srishticpp::time::Duration;
// lang namespace: String, System and the primitive types/literals.
using namespace com::srishticpp::lang;

namespace com::example::time {

class DurationDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Build a 90-second duration and convert it to other units.
      Duration ninety = Duration::ofSeconds(90_sl);

      System::out.println("90s as millis  = "_s
                          + String::valueOf(ninety.toMillis()));
      System::out.println("90s as seconds = "_s
                          + String::valueOf(ninety.toSeconds()));

      // Durations add: 90s + 30s = 2 minutes.
      Duration total = ninety.plus(Duration::ofSeconds(30_sl));
      System::out.println("sum as minutes = "_s
                          + String::valueOf(total.toMinutes()));
      System::out.println("sum toString   = "_s + total.toString());
   }
};
} // namespace com::example::time

SRISHTI_MAIN(com::example::time::DurationDemo)
