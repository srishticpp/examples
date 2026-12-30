// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Kills the worker that handles GET /crash.
#include "com/example/httpserver/workers/CrashHandler.hpp"

#include "com/srishticpp/lang/Runtime.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::httpserver::workers {
void CrashHandler::handle(HttpExchange) {
   System::err.println("fatal: worker crashing on purpose (demo)"_s);
   System::err.flush();
   Runtime::getRuntime().exit(9_si);
}
} // namespace com::example::httpserver::workers
