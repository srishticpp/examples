/*
 * The payment contract the static-plugin example's application resolves by name.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_PLUGIN_PAYMENTPROVIDER_HPP
#define COM_EXAMPLE_PLUGIN_PAYMENTPROVIDER_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"

namespace com::example::plugin {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief The application's stable payment interface.
 *
 * The application core and every plugin compile against this type and nothing
 * else: a plugin registers an implementation under a name, and the core
 * resolves it by that name without ever naming the implementing class.
 */
class PaymentProvider : public DefaultObject {
public:

   /**
    * @brief Creates the provider base.
    */
   PaymentProvider();

   /**
    * @brief Releases the provider.
    */
   ~PaymentProvider() override;

   /**
    * @brief Charges the customer for an order.
    *
    * @param orderId the order to charge for
    * @return the provider's charge identifier
    */
   virtual String charge(const String& orderId) = 0;
};
} // namespace com::example::plugin

#endif // COM_EXAMPLE_PLUGIN_PAYMENTPROVIDER_HPP
