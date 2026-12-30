/*
 * The playground's List tab: a filtered, sortable, reorderable list of the staff.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_LISTPANE_HPP
#define COM_EXAMPLE_MODELVIEW_LISTPANE_HPP

#include "com/example/modelview/EventLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Builds the playground's List tab.
 *
 * @details A `DefaultListModel` of names behind a `SortFilterListModel` behind
 * a `ListView`: the field filters, the check box sorts, and the list keeps its
 * selection on the same people through both. Each row shows the person's
 * figure and team mark from an icon provider and their role as a tooltip. With
 * no filter or sort the rows can be carried -- by the pointer, or by
 * Primary+Alt and an arrow -- and Undo and Redo step through the moves. Every
 * change the names fire goes to the event log.
 *
 * A static-only utility.
 *
 * @par Usage
 * @code
 *   tabs.addTab(Tab("list"_s, "List"_s, ListPane::make(log)));
 * @endcode
 *
 * @since SCPP1.0
 */
class ListPane final {
public:

   /**
    * @brief Makes the tab's content, telling @p log of every change.
    * @param log The playground's event log.
    * @return The content.
    * @par Usage
    * @code
    *   ListPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(EventLog log);

private:
   ListPane() = delete;
};
} // namespace com::example::modelview

#endif
