/*
 * Event PublishSubscribeDemo publishes when an order is placed.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/event/OrderCreated.hpp"

namespace com::example::event {

struct OrderCreated::Data {
   String dOrderId;
};

OrderCreated::OrderCreated(String orderId)
   : mData(SafePointer<Data>::create()) {
   mData->dOrderId = orderId;
}

OrderCreated::~OrderCreated() = default;

String OrderCreated::getOrderId() const {
   return(mData->dOrderId);
}
} // namespace com::example::event
