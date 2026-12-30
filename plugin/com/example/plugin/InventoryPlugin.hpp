/*
 * Static plugin that contributes the stock reservation step.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_INVENTORYPLUGIN_HPP
#define COM_EXAMPLE_PLUGIN_INVENTORYPLUGIN_HPP

#include "com/srishticpp/plugin/Plugin.hpp"
#include "com/srishticpp/plugin/PluginContext.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using com::srishticpp::plugin::Plugin;
using com::srishticpp::plugin::PluginContext;
/// @endcond

/**
 * @brief Plugin "inventory" 1.2.0: contributes the "reserve-stock" workflow step and nothing else.
 *
 * The payment plugin declares a dependency on it, so the host initializes this one first.
 */
class InventoryPlugin final : public Plugin {
public:

   /**
    * @brief Creates the plugin with its descriptor.
    */
   InventoryPlugin();

   /**
    * @brief Registers a ReserveStockStep with the host.
    *
    * @param context this plugin's restricted view of the host
    */
   void initialize(PluginContext context) override;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_INVENTORYPLUGIN_HPP
