/*
 * Event FilteredSubscriptionDemo filters by amount.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/event/PaymentReceived.hpp"

namespace com::example::event {

struct PaymentReceived::Data {
   String dOrderId;
   sint   dAmount { 0_si };
};

PaymentReceived::PaymentReceived(String orderId, sint amount)
   : mData(SafePointer<Data>::create()) {
   mData->dOrderId = orderId;
   mData->dAmount  = amount;
}

PaymentReceived::~PaymentReceived() = default;

String PaymentReceived::getOrderId() const {
   return(mData->dOrderId);
}

sint PaymentReceived::getAmount() const {
   return(mData->dAmount);
}
} // namespace com::example::event
