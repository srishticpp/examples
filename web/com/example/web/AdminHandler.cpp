/*
 * Role-protected route handler in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/AdminHandler.hpp"

namespace com::example::web {

WebResponse AdminHandler::handle(sunused WebRequest request) {
   return(WebResponse::noContent());
}
} // namespace com::example::web
