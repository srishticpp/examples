/*
 * Static plugin that contributes the stock reservation step.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/InventoryPlugin.hpp"

#include "com/example/plugin/ReserveStockStep.hpp"

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/plugin/PluginDescriptorBuilder.hpp"

using namespace com::srishticpp::lang;
using com::srishticpp::plugin::PluginDescriptorBuilder;

namespace com::example::plugin {

InventoryPlugin::InventoryPlugin()
   : Plugin(PluginDescriptorBuilder::identifiedBy("inventory"_s)
            .version("1.2.0"_s)
            .vendor("Srishti"_s)
            .description("Stock reservation"_s)
            .capability("workflow-step"_s)
            .build()) {
}

void InventoryPlugin::initialize(PluginContext context) {
   context.registerWorkflowStep(SafePointer<ReserveStockStep>::create());
}
} // namespace com::example::plugin
