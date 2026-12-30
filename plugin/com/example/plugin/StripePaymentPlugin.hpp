/*
 * Static plugin that contributes a payment service and a workflow step.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_STRIPEPAYMENTPLUGIN_HPP
#define COM_EXAMPLE_PLUGIN_STRIPEPAYMENTPLUGIN_HPP

#include "com/srishticpp/plugin/Plugin.hpp"
#include "com/srishticpp/plugin/PluginContext.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using com::srishticpp::plugin::Plugin;
using com::srishticpp::plugin::PluginContext;
/// @endcond

/**
 * @brief Plugin "stripe-payment" 1.0.0: registers a PaymentProvider service and the "charge-card" step.
 *
 * It depends on "inventory >= 1.0", reads "apiKey" from its own configuration
 * section (default "sk_test"), and publishes "payment.provider.ready" when it starts.
 */
class StripePaymentPlugin final : public Plugin {
public:

   /**
    * @brief Creates the plugin with its descriptor and dependency.
    */
   StripePaymentPlugin();

   /**
    * @brief Registers a StripeProvider as service "stripe" and a ChargeCardStep over it.
    *
    * @param context this plugin's restricted view of the host
    */
   void initialize(PluginContext context) override;

   /**
    * @brief Announces that the payment provider is ready.
    *
    * @param context this plugin's restricted view of the host
    */
   void start(PluginContext context) override;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_STRIPEPAYMENTPLUGIN_HPP
