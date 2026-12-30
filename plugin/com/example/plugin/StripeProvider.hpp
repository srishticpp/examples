/*
 * The payment implementation the static-plugin example's application never names.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_STRIPEPROVIDER_HPP
#define COM_EXAMPLE_PLUGIN_STRIPEPROVIDER_HPP

#include "com/example/plugin/PaymentProvider.hpp"

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::plugin {

/**
 * @brief A stand-in payment provider registered by the payment plugin as "stripe".
 *
 * It contacts nothing: a charge answers "ch_<orderId>_<apiKey>", which is enough
 * to show that the configured key reached the implementation. Copies share one
 * state; the key never changes after construction.
 */
class StripeProvider final : public PaymentProvider {
public:

   /**
    * @brief Creates a provider that charges with the given key.
    *
    * @param apiKey the key read from the plugin's configuration section
    */
   explicit StripeProvider(const String& apiKey);

   /**
    * @brief Answers a charge identifier made from the order and the key.
    *
    * @param orderId the order to charge for
    * @return "ch_<orderId>_<apiKey>"
    */
   String charge(const String& orderId) override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_STRIPEPROVIDER_HPP
