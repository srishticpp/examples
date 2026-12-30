// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Terminates the worker that handles GET /die abnormally.
#include "com/example/httpserver/workers/DieHandler.hpp"

#include "com/srishticpp/lang/Runtime.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {
void DieHandler::handle(HttpExchange) {
   System::err.println("fatal: worker terminating on purpose (demo)"_s);
   System::err.flush();
   Runtime::getRuntime().exit(9_si);
}
} // namespace com::example::httpserver::workers
