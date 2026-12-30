/*
 * In-memory LogHandler used by the custom handler example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LOG_CAPTURINGHANDLER_HPP
#define COM_EXAMPLE_LOG_CAPTURINGHANDLER_HPP

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/log/LogHandler.hpp"
#include "com/srishticpp/log/LogRecord.hpp"

namespace com::example::log {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::log::LogHandler;
using com::srishticpp::log::LogRecord;
/// @endcond

/**
 * @brief A log sink that remembers records instead of writing them out.
 *
 * Each captured line is "<LEVEL> <loggerName> - <message>"; flush() and close()
 * only record that they ran, so the demo can show the whole handler lifecycle.
 * Copies share one state. Publication is serialized by the logging framework's
 * caller, not by this class.
 */
class CapturingHandler final : public LogHandler {
public:

   /**
    * @brief Creates a handler that has captured nothing.
    */
   CapturingHandler();

   /**
    * @brief Captures the record when its level passes this handler's threshold.
    *
    * @param record the record to capture
    */
   void publish(const LogRecord& record) override;

   /**
    * @brief Records that the handler was flushed.
    */
   void flush() override;

   /**
    * @brief Records that the handler was closed.
    */
   void close() override;

   /**
    * @brief Returns the lines captured so far.
    *
    * @return the captured lines, oldest first
    */
   DynamicArray<String> records() const;

   /**
    * @brief Returns whether flush() has run.
    *
    * @return true once flush() has been called
    */
   sbool flushed() const;

   /**
    * @brief Returns whether close() has run.
    *
    * @return true once close() has been called
    */
   sbool closed() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::log

#endif // COM_EXAMPLE_LOG_CAPTURINGHANDLER_HPP
