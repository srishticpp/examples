// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the event log ControlsPlayground keeps at the foot of its window, and its paged models write to.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_LOG_HPP
#define COM_EXAMPLE_UI_CONTROLS_LOG_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief The log at the bottom of the window: the last few events, newest first.
 *
 * @details Copies share one state: every tab and paged model of the playground holds a copy, so each writes to
 * the same line and the same history. Not synchronized; touched only on the UI thread.
 */
class Log final : public DefaultObject {
public:
   /** @brief Makes a log with no label and no lines yet. */
   Log();

   /** @brief Makes the null-state log. */
   Log(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~Log() override;

   /** @brief Whether this is the null-state log. */
   sbool isNull() const override;

   /** @brief The label the newest lines are shown on. */
   SafePointer<Label> getLabel() const;

   /** @brief Sets the label the newest lines are shown on. */
   void setLabel(SafePointer<Label> value);

   /** @brief Records @p line and shows the newest four lines on the label. */
   void note(const String& line);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_LOG_HPP
