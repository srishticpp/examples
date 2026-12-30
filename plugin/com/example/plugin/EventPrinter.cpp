/*
 * Plugin event listener the static-plugin example's application installs.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/EventPrinter.hpp"

#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::plugin {

void EventPrinter::onEvent(const PluginEvent& event) {
   System::out.formatln("  event: {} from {}"_s, event.getName(), event.getSourcePluginId());
}
} // namespace com::example::plugin
