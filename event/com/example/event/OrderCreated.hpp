/*
 * Event PublishSubscribeDemo publishes when an order is placed.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_EVENT_ORDERCREATED_HPP
#define COM_EXAMPLE_EVENT_ORDERCREATED_HPP

#include "com/srishticpp/event/Event.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::event {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::event::Event;
/// @endcond

/**
 * @brief Published when an order is created; PublishSubscribeDemo delivers it by exact type.
 *
 * An application event is a plain immutable value deriving from Event, which
 * stamps it with the time it was constructed. Its fields live in a private
 * Data holder that copies share; nothing changes after construction, so a
 * shared holder is indistinguishable from a copied one.
 *
 * @since SCPP1.0
 */
class OrderCreated final : public Event {
public:

   /**
    * @brief Creates the event.
    *
    * @param orderId the new order's id
    */
   explicit OrderCreated(String orderId);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~OrderCreated() override;

   /**
    * @brief Returns the new order's id.
    *
    * @return the new order's id
    */
   String getOrderId() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::event

#endif // COM_EXAMPLE_EVENT_ORDERCREATED_HPP
