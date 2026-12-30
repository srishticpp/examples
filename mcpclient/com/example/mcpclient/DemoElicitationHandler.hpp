/*
 * Elicitation handler that answers a server's question for the user.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPCLIENT_DEMOELICITATIONHANDLER_HPP
#define COM_EXAMPLE_MCPCLIENT_DEMOELICITATIONHANDLER_HPP

#include "com/srishticpp/mcp/client/McpElicitationHandler.hpp"

namespace com::example::mcpclient {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::mcp::client;
using namespace com::srishticpp::mcp;
/// @endcond

/// The elicitation handler owns the user interaction: present the server's
/// message, collect input matching the requested schema, or decline.
class DemoElicitationHandler final : public McpElicitationHandler {
public:
   /// @brief Implements elicit() for this example; see the definition.
   McpElicitResult elicit(const McpElicitRequest& request) override;
};
} // namespace com::example::mcpclient

#endif // COM_EXAMPLE_MCPCLIENT_DEMOELICITATIONHANDLER_HPP
