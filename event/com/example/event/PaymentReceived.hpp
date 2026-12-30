/*
 * Event FilteredSubscriptionDemo filters by amount.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_EVENT_PAYMENTRECEIVED_HPP
#define COM_EXAMPLE_EVENT_PAYMENTRECEIVED_HPP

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
 * @brief Published when a payment arrives; FilteredSubscriptionDemo escalates only the large ones.
 *
 * An application event is a plain immutable value deriving from Event, which
 * stamps it with the time it was constructed. Its fields live in a private
 * Data holder that copies share; nothing changes after construction, so a
 * shared holder is indistinguishable from a copied one.
 *
 * @since SCPP1.0
 */
class PaymentReceived final : public Event {
public:

   /**
    * @brief Creates the event.
    *
    * @param orderId the id of the order paid for
    * @param amount the amount paid
    */
   PaymentReceived(String orderId, sint amount);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~PaymentReceived() override;

   /**
    * @brief Returns the id of the order paid for.
    *
    * @return the id of the order paid for
    */
   String getOrderId() const;

   /**
    * @brief Returns the amount paid.
    *
    * @return the amount paid
    */
   sint getAmount() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::event

#endif // COM_EXAMPLE_EVENT_PAYMENTRECEIVED_HPP
