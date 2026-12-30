// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / time: measuring elapsed monotonic time.
//
// Stopwatch is a Srishti convenience (no direct java.time equivalent; closest is
// Guava's Stopwatch). start() begins timing, stop() ends it, and
// elapsedDuration() returns a Duration. Elapsed time varies run-to-run, so the
// values are printed as labels rather than compared to fixed numbers.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Stopwatch.hpp"

using com::srishticpp::time::Stopwatch;
// lang namespace: String, System and the primitive types/literals.
using namespace com::srishticpp::lang;

namespace com::example::time {

class StopwatchDemo {
public:
   static void main(sunused const Array<String>& args) {
      // Time a small unit of work.
      Stopwatch sw;

      sw.start();
      slong acc = 0_sl;
      for (sint i = 0_si; i < 1000000_si; ++i) {
         acc += i;
      }
      sw.stop();

      // The sum is deterministic; the elapsed time is not (label only).
      System::out.println("loop sum = "_s + String::valueOf(acc));
      System::out.println("elapsed  = "_s + sw.elapsedDuration().toString());
   }
};
} // namespace com::example::time

SRISHTI_MAIN(com::example::time::StopwatchDemo)
