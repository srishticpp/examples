// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The controls the popover example reads from and writes to, shared by its
// listeners through copies of one PopoverParts.
#pragma once

#ifndef COM_EXAMPLE_UI_DIALOGS_POPOVERPARTS_HPP
#define COM_EXAMPLE_UI_DIALOGS_POPOVERPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::dialogs {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief Everything the popover screen reads from or writes to.
 *
 * @details Copies share one state: the demo makes one and every listener captures
 * a copy, so they all see the same controls, and the popover one listener makes
 * on first use is the one the others hide. Not synchronized; touched only on
 * the UI thread.
 */
class PopoverParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no controls yet. */
   PopoverParts();

   /** @brief Makes the null-state parts. */
   PopoverParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~PopoverParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The filter popover; null until it is first opened. */
   SafePointer<Popover> getFilter() const;

   /** @brief Sets the filter popover; null until it is first opened. */
   void setFilter(SafePointer<Popover> value);

   /** @brief The field giving how many days back to look. */
   SafePointer<NumericField> getSince() const;

   /** @brief Sets the field giving how many days back to look. */
   void setSince(SafePointer<NumericField> value);

   /** @brief The switch that keeps failed runs only. */
   SafePointer<Switch> getFailed() const;

   /** @brief Sets the switch that keeps failed runs only. */
   void setFailed(SafePointer<Switch> value);

   /** @brief The field a run's name must contain. */
   SafePointer<SearchField> getNamed() const;

   /** @brief Sets the field a run's name must contain. */
   void setNamed(SafePointer<SearchField> value);

   /** @brief The line that says what the filter keeps. */
   SafePointer<Label> getSummary() const;

   /** @brief Sets the line that says what the filter keeps. */
   void setSummary(SafePointer<Label> value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::dialogs

#endif // COM_EXAMPLE_UI_DIALOGS_POPOVERPARTS_HPP
