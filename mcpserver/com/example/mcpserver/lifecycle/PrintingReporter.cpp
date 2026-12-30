/*
 * Progress reporter that prints each notification.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/lifecycle/PrintingReporter.hpp"

#include "com/srishticpp/lang/System.hpp"

namespace com::example::mcpserver::lifecycle {

void PrintingReporter::report(const McpProgressNotification& notification) {
   System::out.println("  progress -> "_s +
                       McpProgressCodec::encodeNotification(notification)
                       .toJson());
}
} // namespace com::example::mcpserver::lifecycle
