/*
 * Route handler that always fails, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/FailureHandler.hpp"

#include "com/example/web/DemoFailure.hpp"

namespace com::example::web {

WebResponse FailureHandler::handle(sunused WebRequest request) {
   throw DemoFailure();
}
} // namespace com::example::web
