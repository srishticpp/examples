// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Sends Srishti's System::out and System::err to Apple's unified log.
#pragma once

#ifndef COM_EXAMPLE_INTEGRATION_UNIFIEDLOGOUTPUT_HPP
#define COM_EXAMPLE_INTEGRATION_UNIFIEDLOGOUTPUT_HPP

namespace com::example::integration {

class UnifiedLogOutput final {
public:
  // System::out writes to the process's stdout, which a launched iOS app does
  // not show anywhere a user or tester looks -- only an attached Xcode
  // debugger displays it. After install(), each line is an os_log entry:
  // default level for System::out, error level for System::err. Idempotent.
  static void install();

private:
  UnifiedLogOutput() = delete;
};

} // namespace com::example::integration

#endif // COM_EXAMPLE_INTEGRATION_UNIFIEDLOGOUTPUT_HPP
