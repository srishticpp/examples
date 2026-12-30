/*
 * Static plugin that contributes a payment service and a workflow step.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/StripePaymentPlugin.hpp"

#include "com/example/plugin/ChargeCardStep.hpp"
#include "com/example/plugin/PaymentProvider.hpp"
#include "com/example/plugin/StripeProvider.hpp"

#include "com/srishticpp/config/Config.hpp"
#include "com/srishticpp/json/JsonObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/plugin/PluginDescriptorBuilder.hpp"

using com::srishticpp::json::JsonObject;
using namespace com::srishticpp::lang;
using com::srishticpp::plugin::PluginDescriptorBuilder;

namespace com::example::plugin {

StripePaymentPlugin::StripePaymentPlugin()
   : Plugin(PluginDescriptorBuilder::identifiedBy("stripe-payment"_s)
            .version("1.0.0"_s)
            .apiVersion(1_si)
            .vendor("Srishti"_s)
            .dependsOn("inventory >= 1.0"_s)
            .capability("payment-provider"_s)
            .capability("workflow-step"_s)
            .build()) {
}

void StripePaymentPlugin::initialize(PluginContext context) {
   // The plugin sees only its own section of the host's configuration.
   const String apiKey = context.getConfiguration().getStringOrDefault("apiKey"_s, "sk_test"_s);

   SafePointer<StripeProvider> provider = SafePointer<StripeProvider>::create(apiKey);

   context.registerService<PaymentProvider>("stripe"_s, provider);
   context.registerWorkflowStep(SafePointer<ChargeCardStep>::create(provider));
}

void StripePaymentPlugin::start(PluginContext context) {
   JsonObject payload;

   payload.put("provider"_s, "stripe"_s);
   context.publishEvent("payment.provider.ready"_s, payload);
}
} // namespace com::example::plugin
