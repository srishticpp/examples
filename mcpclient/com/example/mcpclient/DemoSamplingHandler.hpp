/*
 * Sampling handler that answers a server's model request deterministically.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPCLIENT_DEMOSAMPLINGHANDLER_HPP
#define COM_EXAMPLE_MCPCLIENT_DEMOSAMPLINGHANDLER_HPP

#include "com/srishticpp/mcp/client/McpSamplingHandler.hpp"

namespace com::example::mcpclient {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using namespace com::srishticpp::mcp::client;
using namespace com::srishticpp::mcp;
/// @endcond

/// The sampling handler owns model access. Per the specification it should
/// keep a human in the loop; this demo just "generates" deterministically.
class DemoSamplingHandler final : public McpSamplingHandler {
public:
   /// @brief Implements createMessage() for this example; see the definition.
   McpCreateMessageResult createMessage(const McpCreateMessageRequest& request) override;
};
} // namespace com::example::mcpclient

#endif // COM_EXAMPLE_MCPCLIENT_DEMOSAMPLINGHANDLER_HPP
