/*
 * Plugin event listener the dynamic-plugin example's host installs.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_DYNAMICEVENTPRINTER_HPP
#define COM_EXAMPLE_PLUGIN_DYNAMICEVENTPRINTER_HPP

#include "com/srishticpp/plugin/PluginEvent.hpp"
#include "com/srishticpp/plugin/PluginEventListener.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using com::srishticpp::plugin::PluginEvent;
using com::srishticpp::plugin::PluginEventListener;
/// @endcond

/**
 * @brief Prints every event the loaded dynamic plugin publishes, payload included.
 *
 * Unlike EventPrinter, which serves the static-plugin example, it also prints
 * the payload, because the payload is what crossed the C ABI.
 */
class DynamicEventPrinter final : public PluginEventListener {
public:

   /**
    * @brief Prints "event: <name> from <plugin id> <payload>".
    *
    * @param event the published event
    */
   void onEvent(const PluginEvent& event) override;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_DYNAMICEVENTPRINTER_HPP
