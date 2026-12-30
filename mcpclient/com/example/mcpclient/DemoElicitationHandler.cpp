/*
 * Elicitation handler that answers a server's question for the user.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/mcpclient/DemoElicitationHandler.hpp"

#include "com/srishticpp/json/Json.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::json;

namespace com::example::mcpclient {

McpElicitResult DemoElicitationHandler::elicit(const McpElicitRequest& request) {
   System::out.println("server asks user: "_s + request.getMessage());
   return(McpElicitResult::accept(
             Json::parse(R"({"name":"Maya"})"_s).asObject()));
}
} // namespace com::example::mcpclient
