/*
 * Plugin event listener the dynamic-plugin example's host installs.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/DynamicEventPrinter.hpp"

#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/System.hpp"

using namespace com::srishticpp::lang;

namespace com::example::plugin {

void DynamicEventPrinter::onEvent(const PluginEvent& event) {
   System::out.formatln(
      "  event: {} from {} {}"_s,
      event.getName(), event.getSourcePluginId(), event.getPayload().toString());
}
} // namespace com::example::plugin
