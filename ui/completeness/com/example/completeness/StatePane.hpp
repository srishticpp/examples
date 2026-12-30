/*
 * The playground tab of A traffic light run by a state machine.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COMPLETENESS_STATEPANE_HPP
#define COM_EXAMPLE_COMPLETENESS_STATEPANE_HPP

#include "com/example/completeness/PlaygroundLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::completeness {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief The playground tab of A traffic light run by a state machine.
 * @since SCPP1.0
 */
class StatePane final {
public:

   /**
    * @brief A traffic light run by a state machine.
    * @param log Where the tab notes what the reader did.
    * @return The tab.
    * @par Usage
    * @code
    *   SafePointer<Component> tab = StatePane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(PlaygroundLog log);

   StatePane() = delete;
};
} // namespace com::example::completeness

#endif // COM_EXAMPLE_COMPLETENESS_STATEPANE_HPP
