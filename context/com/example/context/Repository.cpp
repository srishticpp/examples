/*
 * Leaf bean of the application context examples.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/context/Repository.hpp"

namespace com::example::context {

String Repository::find(const String& id) const {
   return("row("_s + id + ")"_s);
}
} // namespace com::example::context
