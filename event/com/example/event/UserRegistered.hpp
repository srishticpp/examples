/*
 * Event ErrorHandlingDemo publishes to one broken and two working listeners.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_EVENT_USERREGISTERED_HPP
#define COM_EXAMPLE_EVENT_USERREGISTERED_HPP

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
 * @brief Published when a user signs up; ErrorHandlingDemo shows one failing listener not stopping the rest.
 *
 * An application event is a plain immutable value deriving from Event, which
 * stamps it with the time it was constructed. Its fields live in a private
 * Data holder that copies share; nothing changes after construction, so a
 * shared holder is indistinguishable from a copied one.
 *
 * @since SCPP1.0
 */
class UserRegistered final : public Event {
public:

   /**
    * @brief Creates the event.
    *
    * @param email the new user's email address
    */
   explicit UserRegistered(String email);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~UserRegistered() override;

   /**
    * @brief Returns the new user's email address.
    *
    * @return the new user's email address
    */
   String getEmail() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::event

#endif // COM_EXAMPLE_EVENT_USERREGISTERED_HPP
