/*
 * Event ListenerPriorityDemo delivers to listeners in priority order.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_EVENT_CONFIGURATIONCHANGED_HPP
#define COM_EXAMPLE_EVENT_CONFIGURATIONCHANGED_HPP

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
 * @brief Published when a configuration key changes; ListenerPriorityDemo orders its listeners by priority.
 *
 * An application event is a plain immutable value deriving from Event, which
 * stamps it with the time it was constructed. Its fields live in a private
 * Data holder that copies share; nothing changes after construction, so a
 * shared holder is indistinguishable from a copied one.
 *
 * @since SCPP1.0
 */
class ConfigurationChanged final : public Event {
public:

   /**
    * @brief Creates the event.
    *
    * @param key the key that changed
    */
   explicit ConfigurationChanged(String key);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~ConfigurationChanged() override;

   /**
    * @brief Returns the key that changed.
    *
    * @return the key that changed
    */
   String getKey() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::event

#endif // COM_EXAMPLE_EVENT_CONFIGURATIONCHANGED_HPP
