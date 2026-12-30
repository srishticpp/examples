/*
 * In-memory LogHandler used by the custom handler example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/log/CapturingHandler.hpp"

#include "com/srishticpp/log/LogLevel.hpp"

namespace com::example::log {

using com::srishticpp::log::LogLevel;

struct CapturingHandler::Data {
   DynamicArray<String> dRecords;
   sbool                dFlushed = false;
   sbool                dClosed  = false;
};

CapturingHandler::CapturingHandler() : mData(SafePointer<Data>::create()) {
}

void CapturingHandler::publish(const LogRecord& record) {
   record.requireNonNull("record");
   if (!isLoggable(record)) {
      return;
   }
   String level;
   switch (record.level()) {
   case LogLevel::TRACE: level = "TRACE"_s;
      break;

   case LogLevel::DEBUG: level = "DEBUG"_s;
      break;

   case LogLevel::INFO:  level = "INFO"_s;
      break;

   case LogLevel::WARN:  level = "WARN"_s;
      break;

   case LogLevel::ERROR: level = "ERROR"_s;
      break;

   case LogLevel::FATAL: level = "FATAL"_s;
      break;

   default:              level = "OFF"_s;
      break;
   }
   mData->dRecords.add(String::format("{} {} - {}"_s, level, record.loggerName(), record.message()));
}

void CapturingHandler::flush() {
   mData->dFlushed = true;
}

void CapturingHandler::close() {
   mData->dClosed = true;
}

DynamicArray<String> CapturingHandler::records() const {
   return(mData->dRecords);
}

sbool CapturingHandler::flushed() const {
   return(mData->dFlushed);
}

sbool CapturingHandler::closed() const {
   return(mData->dClosed);
}
} // namespace com::example::log
