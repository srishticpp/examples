/*
 * Application service the greet tool delegates to.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpserver/tools/GreetingService.hpp"

namespace com::example::mcpserver::tools {

String GreetingService::greet(const String& name) const {
   return("Hello, "_s + name + "! Welcome to Srishti MCP."_s);
}
} // namespace com::example::mcpserver::tools
