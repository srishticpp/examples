/*
 * Progress reporter that prints each notification.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_LIFECYCLE_PRINTINGREPORTER_HPP
#define COM_EXAMPLE_MCPSERVER_LIFECYCLE_PRINTINGREPORTER_HPP

#include "com/srishticpp/mcp/server/McpProgressReporter.hpp"

namespace com::example::mcpserver::lifecycle {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::mcp::server;
using namespace com::srishticpp::mcp;
/// @endcond

/// Transports install a real reporter (STDIO writes notifications/progress
/// lines); this demo reporter just prints what would go on the wire.
class PrintingReporter final : public McpProgressReporter {
public:
   /// @brief Implements report() for this example; see the definition.
   void report(const McpProgressNotification& notification) override;
};
} // namespace com::example::mcpserver::lifecycle

#endif // COM_EXAMPLE_MCPSERVER_LIFECYCLE_PRINTINGREPORTER_HPP
