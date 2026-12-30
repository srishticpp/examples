/*
 * Event AsyncPublishDemo publishes on a caller-owned executor.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_EVENT_REPORTREQUESTED_HPP
#define COM_EXAMPLE_EVENT_REPORTREQUESTED_HPP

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
 * @brief Asks for a report to be built; AsyncPublishDemo publishes it asynchronously.
 *
 * An application event is a plain immutable value deriving from Event, which
 * stamps it with the time it was constructed. Its fields live in a private
 * Data holder that copies share; nothing changes after construction, so a
 * shared holder is indistinguishable from a copied one.
 *
 * @since SCPP1.0
 */
class ReportRequested final : public Event {
public:

   /**
    * @brief Creates the event.
    *
    * @param name the name of the report
    */
   explicit ReportRequested(String name);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~ReportRequested() override;

   /**
    * @brief Returns the name of the report.
    *
    * @return the name of the report
    */
   String getName() const;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::event

#endif // COM_EXAMPLE_EVENT_REPORTREQUESTED_HPP
