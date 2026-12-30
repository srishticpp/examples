/*
 * The playground's Form tab: one record of the staff table in a form through a DataWidgetMapper.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_FORMPANE_HPP
#define COM_EXAMPLE_MODELVIEW_FORMPANE_HPP

#include "com/example/modelview/EventLog.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Component.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
/// @endcond

/**
 * @brief Builds the playground's Form tab.
 *
 * @details The staff in a `TableView` and, beside it, one of them in a form:
 * a field each for the name, the team and the role, mapped to their columns
 * by a `DataWidgetMapper`. Previous and Next move through the records;
 * leaving a field writes it, or -- with "Write as I go" off -- nothing is
 * written until Submit, and Revert puts the record's values back. A name
 * left empty is refused and said so under the form. Every change the model
 * fires goes to the event log.
 *
 * A static-only utility.
 *
 * @par Usage
 * @code
 *   tabs.addTab(Tab("form"_s, "Form"_s, FormPane::make(log)));
 * @endcode
 *
 * @since SCPP1.0
 */
class FormPane final {
public:

   /**
    * @brief Makes the tab's content, telling @p log of every change.
    * @param log The playground's event log.
    * @return The content.
    * @par Usage
    * @code
    *   FormPane::make(log);
    * @endcode
    */
   static SafePointer<com::srishticpp::ui::Component> make(EventLog log);

private:
   FormPane() = delete;
};
} // namespace com::example::modelview

#endif
