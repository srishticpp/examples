/*
 * Error handler ErrorHandlingDemo installs on its bus.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_EVENT_REPORTINGERRORHANDLER_HPP
#define COM_EXAMPLE_EVENT_REPORTINGERRORHANDLER_HPP

#include "com/srishticpp/event/Event.hpp"
#include "com/srishticpp/event/EventErrorHandler.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/Throwable.hpp"

namespace com::example::event {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
using com::srishticpp::event::Event;
using com::srishticpp::event::EventErrorHandler;
/// @endcond

/**
 * @brief Prints each listener failure the bus reports to it.
 *
 * The handler decides the policy: log it, count it, alert on it. It must not
 * throw -- it is the last line of defence. Stateless.
 *
 * @since SCPP1.0
 */
class ReportingErrorHandler final : public DefaultObject,
   public EventErrorHandler {
public:

   /**
    * @brief Prints the event and the failure's message.
    *
    * @param event the event whose listener failed
    * @param failure what the listener threw
    */
   void handleError(const Event& event, const Throwable& failure) override;
};
} // namespace com::example::event

#endif // COM_EXAMPLE_EVENT_REPORTINGERRORHANDLER_HPP
