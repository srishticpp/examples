/*
 * Collects log messages so a demo can wait for a supervisor event.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

// Collects log messages so a demo can wait for a supervisor event.
#pragma once

#ifndef COM_EXAMPLE_HTTPSERVER_WORKERS_LOGWATCH_HPP
#define COM_EXAMPLE_HTTPSERVER_WORKERS_LOGWATCH_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"
#include "com/srishticpp/log/LogHandler.hpp"
#include "com/srishticpp/log/LogRecord.hpp"

namespace com::example::httpserver::workers {
/// @cond INTERNAL
using com::srishticpp::lang::SafePointer;
using com::srishticpp::lang::slong;
using com::srishticpp::lang::String;
using com::srishticpp::log::LogHandler;
using com::srishticpp::log::LogRecord;
/// @endcond

/// Watches the process's own log stream so a demo can wait for the
/// supervisor's monitoring messages instead of sleeping blind. An application
/// uses the same hook to raise alerts on "sent no heartbeat for" (hung worker)
/// or "no workers left" (fleet down) instead of grepping logs.
///
/// Thread-safe: the logger publishes from the supervisor's threads while the
/// demo waits on its own.
class LogWatch final : public LogHandler {
public:
   /// Builds a watch that has seen no messages yet.
   LogWatch();

   /// Records the message of every published record.
   void publish(const LogRecord& record) override;

   /// Does nothing: messages are kept in memory.
   void flush() override;

   /// Does nothing: there is nothing to release.
   void close() override;

   /// Waits up to {@code timeoutMillis} for a message containing
   /// {@code fragment}.
   ///
   /// @return the first such message, or a null String when none arrived in time
   String awaitMessage(const String& fragment, slong timeoutMillis) const;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::httpserver::workers

#endif // COM_EXAMPLE_HTTPSERVER_WORKERS_LOGWATCH_HPP
