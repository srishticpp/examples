// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Sends Srishti's System::out and System::err to logcat.
#pragma once

#ifndef COM_EXAMPLE_INTEGRATION_LOGCATOUTPUT_HPP
#define COM_EXAMPLE_INTEGRATION_LOGCATOUTPUT_HPP

namespace com::example::integration {

class LogcatOutput final {
public:
  // An Android app's stdout and stderr are connected to /dev/null, so
  // System::out.println -- and log's ConsoleHandler, which writes through it
  // -- would print nowhere. After install(), each line becomes a logcat entry
  // with tag "Srishti": INFO for System::out, WARN for System::err. Idempotent.
  static void install();

private:
  LogcatOutput() = delete;
};

} // namespace com::example::integration

#endif // COM_EXAMPLE_INTEGRATION_LOGCATOUTPUT_HPP
