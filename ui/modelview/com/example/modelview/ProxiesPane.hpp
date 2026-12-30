/*
 * The playground's Proxies tab: one table through identity, transpose and concatenate proxies.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_PROXIESPANE_HPP
#define COM_EXAMPLE_MODELVIEW_PROXIESPANE_HPP

#include "com/example/modelview/EventLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Builds the playground's Proxies tab.
 *
 * @details A small table of cities shown four ways at once: as it is; through
 * an `IdentityTableModel` whose value mapper shows the names in capitals;
 * through a `TransposeTableModel`, a city a column; and, with a second table
 * of towns, through a `ConcatenateTableModel`, one after the other. The
 * buttons change the two source tables, and every view follows. Every change
 * the proxies fire goes to the event log.
 *
 * A static-only utility.
 *
 * @par Usage
 * @code
 *   tabs.addTab(Tab("proxies"_s, "Proxies"_s, ProxiesPane::make(log)));
 * @endcode
 *
 * @since SCPP1.0
 */
class ProxiesPane final {
public:

   /**
    * @brief Makes the tab's content, telling @p log of every change.
    * @param log The playground's event log.
    * @return The content.
    * @par Usage
    * @code
    *   ProxiesPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(EventLog log);

private:
   ProxiesPane() = delete;
};
} // namespace com::example::modelview

#endif
