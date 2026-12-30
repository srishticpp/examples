/*
 * The playground's Table tab: the staff in a table with painters, editors, carrying and undo.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_TABLEPANE_HPP
#define COM_EXAMPLE_MODELVIEW_TABLEPANE_HPP

#include "com/example/modelview/EventLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Builds the playground's Table tab.
 *
 * @details A `StaffTable` in a `TableView`. The Team column is drawn by an
 * `IconCellPainter` -- each team's mark -- and edited with a
 * `ChoiceCellEditor` of the three teams; Progress is drawn as a bar and On
 * site as a tick, the built-in painters their kinds name; the rest are typed
 * into. Rows can be carried by the pointer. Every edit and every carry is a
 * step of the table's history, which Undo and Redo walk, and every change the
 * model fires goes to the event log.
 *
 * A static-only utility.
 *
 * @par Usage
 * @code
 *   tabs.addTab(Tab("table"_s, "Table"_s, TablePane::make(log)));
 * @endcode
 *
 * @since SCPP1.0
 */
class TablePane final {
public:

   /**
    * @brief Makes the tab's content, telling @p log of every change.
    * @param log The playground's event log.
    * @return The content.
    * @par Usage
    * @code
    *   TablePane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(EventLog log);

private:
   TablePane() = delete;
};
} // namespace com::example::modelview

#endif
