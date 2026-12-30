// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti logging: structured JSON output with JsonFormatter.
//
// A LogFormatter turns a LogRecord into text; a LogHandler then writes that text
// to its sink. Swapping the formatter changes the wire format without touching
// the logging call sites -- the same idea as choosing a JSON layout in Logback.
// JsonFormatter emits one compact JSON object per record (NDJSON), ideal for log
// aggregators. Here we format records directly so the run prints the JSON lines.
#include "com/srishticpp/lang/Main.hpp"
#include "com/srishticpp/lang/Optional.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"
#include "com/srishticpp/lang/Throwable.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/log/JsonFormatter.hpp"
#include "com/srishticpp/log/LogLevel.hpp"
#include "com/srishticpp/log/LogRecord.hpp"
#include "com/srishticpp/time/Instant.hpp"

// lang namespace: brings in String, System, primitive types and the integer
// literal suffixes (_sl, _si) used to build the LogRecord below.
using com::srishticpp::time::Instant;
using namespace com::srishticpp::lang;
using namespace com::srishticpp::log;

namespace com::example::log {

/**
 * @brief Formats three log records as NDJSON lines with JsonFormatter.
 */
class JsonFormatterDemo {
public:
   static void main(sunused const Array<String>& args) {
      JsonFormatter formatter;

      // format() returns one NDJSON line (already newline-terminated); print() keeps
      // the formatter's own line separator intact.
      System::out.print(formatter.format(makeRecord(LogLevel::INFO, "user signed in"_s)));
      System::out.print(formatter.format(makeRecord(LogLevel::WARN, "cache miss"_s)));
      System::out.print(formatter.format(makeRecord(LogLevel::ERROR, "payment declined"_s)));
   }

private:

   /**
    * @brief Builds a record with a fixed timestamp and thread so the JSON is deterministic.
    */
   static LogRecord makeRecord(LogLevel level, const String& message) {
      return(LogRecord(level,
                       "com.example.JsonApp"_s,
                       message,
                       Optional<Throwable>::empty(),
                       Instant::ofEpochMillis(1000_sl),
                       "main"_s,
                       1_sl,
                       NativeSourceLocation::current()));
   }
};
} // namespace com::example::log

SRISHTI_MAIN(com::example::log::JsonFormatterDemo)
