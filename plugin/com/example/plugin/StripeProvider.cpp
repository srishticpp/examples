/*
 * The payment implementation the static-plugin example's application never names.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/plugin/StripeProvider.hpp"

namespace com::example::plugin {

struct StripeProvider::Data {
   String dApiKey;
};

StripeProvider::StripeProvider(const String& apiKey) : mData(SafePointer<Data>::create()) {
   mData->dApiKey = apiKey;
}

String StripeProvider::charge(const String& orderId) {
   return(String::format("ch_{}_{}"_s, orderId, mData->dApiKey));
}
} // namespace com::example::plugin
