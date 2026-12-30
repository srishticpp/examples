/*
 * The playground's Tree tab: the company's teams and their people, searched, carried and undone.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_TREEPANE_HPP
#define COM_EXAMPLE_MODELVIEW_TREEPANE_HPP

#include "com/example/modelview/EventLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Builds the playground's Tree tab.
 *
 * @details A `DefaultTreeModel` of the company, its teams and their people,
 * behind a `FilterTreeModel` behind a `TreeView`: the search keeps every match
 * and the teams above it. Teams show a folder and people their figure from an
 * icon provider, with their role as a tooltip. With no search the tree is
 * reorderable: a person goes into a team, a team only beside another, as the
 * drop validator says, and Undo and Redo step through the moves. Every change
 * the model fires goes to the event log.
 *
 * A static-only utility.
 *
 * @par Usage
 * @code
 *   tabs.addTab(Tab("tree"_s, "Tree"_s, TreePane::make(log)));
 * @endcode
 *
 * @since SCPP1.0
 */
class TreePane final {
public:

   /**
    * @brief Makes the tab's content, telling @p log of every change.
    * @param log The playground's event log.
    * @return The content.
    * @par Usage
    * @code
    *   TreePane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(EventLog log);

private:
   TreePane() = delete;
};
} // namespace com::example::modelview

#endif
