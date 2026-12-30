/*
 * Plugin event listener the static-plugin example's application installs.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_EVENTPRINTER_HPP
#define COM_EXAMPLE_PLUGIN_EVENTPRINTER_HPP

#include "com/srishticpp/plugin/PluginEvent.hpp"
#include "com/srishticpp/plugin/PluginEventListener.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using com::srishticpp::plugin::PluginEvent;
using com::srishticpp::plugin::PluginEventListener;
/// @endcond

/**
 * @brief Prints the name and source plugin of every event any plugin publishes.
 */
class EventPrinter final : public PluginEventListener {
public:

   /**
    * @brief Prints "event: <name> from <plugin id>".
    *
    * @param event the published event
    */
   void onEvent(const PluginEvent& event) override;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_EVENTPRINTER_HPP
