/*
 * Authentication resolver that never authenticates, in the application features example.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/web/AnonymousResolver.hpp"

namespace com::example::web {

Optional<Authentication> AnonymousResolver::resolve(sunused const WebRequest& request) const {
   return(Optional<Authentication>::empty());
}
} // namespace com::example::web
