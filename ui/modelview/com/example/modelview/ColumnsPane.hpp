/*
 * The playground's Columns tab: a StandardItemModel in a multi-column tree and, beside it, as a table.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_COLUMNSPANE_HPP
#define COM_EXAMPLE_MODELVIEW_COLUMNSPANE_HPP

#include "com/example/modelview/EventLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Builds the playground's Columns tab.
 *
 * @details A `StandardItemModel` of files -- a name, a size, a kind and a
 * note in each row, rows under rows -- shown twice. In a `TreeView` with a
 * column for each: headings that sort when clicked and resize when their
 * edge is dragged, values typed over in place where the item allows it, rows
 * carried where the items' flags allow, and a current cell the arrow keys
 * move once cell navigation is on. And as a `TableView` over
 * `StandardItemModel::tableModel()`: the top-level rows, following the same
 * model. Every change the model fires goes to the event log.
 *
 * A static-only utility.
 *
 * @par Usage
 * @code
 *   tabs.addTab(Tab("columns"_s, "Columns"_s, ColumnsPane::make(log)));
 * @endcode
 *
 * @since SCPP1.0
 */
class ColumnsPane final {
public:

   /**
    * @brief Makes the tab's content, telling @p log of every change.
    * @param log The playground's event log.
    * @return The content.
    * @par Usage
    * @code
    *   ColumnsPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(EventLog log);

private:
   ColumnsPane() = delete;
};
} // namespace com::example::modelview

#endif
