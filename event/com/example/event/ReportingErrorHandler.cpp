/*
 * Error handler ErrorHandlingDemo installs on its bus.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/event/ReportingErrorHandler.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::event {

void ReportingErrorHandler::handleError(const Event& event, const Throwable& failure) {
   System::out.formatln("  handler: {} failed with {}"_s, event, failure.getMessage());
}
} // namespace com::example::event
