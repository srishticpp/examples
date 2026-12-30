/*
 * Application service the greet tool delegates to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MCPSERVER_TOOLS_GREETINGSERVICE_HPP
#define COM_EXAMPLE_MCPSERVER_TOOLS_GREETINGSERVICE_HPP

#include "com/srishticpp/lang/String.hpp"

namespace com::example::mcpserver::tools {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/// An ordinary application service: no MCP types anywhere.
class GreetingService {
public:

   /**
    * @brief Greets a person by name.
    *
    * @param name who to greet
    * @return the greeting
    */
   String greet(const String& name) const;
};
} // namespace com::example::mcpserver::tools

#endif // COM_EXAMPLE_MCPSERVER_TOOLS_GREETINGSERVICE_HPP
