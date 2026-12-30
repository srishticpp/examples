// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti Core / time: pattern-based date formatting and parsing.
//
// SimpleDateFormat mirrors java.text.SimpleDateFormat -- it formats a Date to
// text and parses text back to a Date using a pattern string. To stay
// deterministic, the demo formats a fixed Date (the Unix epoch) in UTC, then
// parses a fixed string in UTC and prints its epoch millis.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/time/Date.hpp"
#include "com/srishticpp/time/SimpleDateFormat.hpp"
#include "com/srishticpp/time/TimeZone.hpp"

using namespace com::srishticpp::time;
// lang namespace: String, System and the primitive types/literals.
using namespace com::srishticpp::lang;

namespace com::example::time {

class SimpleDateFormatDemo {
public:
   static void main(sunused const Array<String>& args) {
      SimpleDateFormat format("yyyy-MM-dd HH:mm:ss"_s);

      // Format a fixed instant (epoch = 0 ms) in UTC for a deterministic result.
      Date epoch(0_sl);

      System::out.println("epoch formatted = "_s
                          + format.format(epoch, TimeZone::utc()));

      // Parse a fixed string in UTC and recover its epoch millis.
      Date parsed = format.parse("2024-06-15 12:30:00"_s, TimeZone::utc());
      System::out.println("parsed epoch ms = "_s
                          + String::valueOf(parsed.getTime()));
      System::out.println("reformatted     = "_s
                          + format.format(parsed, TimeZone::utc()));
   }
};
} // namespace com::example::time

SRISHTI_MAIN(com::example::time::SimpleDateFormatDemo)
