/*
 * Lifecycle-aware bean of the application context examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/context/Connection.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

namespace com::example::context {

void Connection::afterPropertiesSet() {
   System::out.println("  Connection: opened"_s);
}

void Connection::destroy() {
   System::out.println("  Connection: closed"_s);
}
} // namespace com::example::context
