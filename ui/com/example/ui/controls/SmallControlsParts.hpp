// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: every control SmallControlsDemo's search and calculator listeners share.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_SMALLCONTROLSPARTS_HPP
#define COM_EXAMPLE_UI_CONTROLS_SMALLCONTROLSPARTS_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::time;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/**
 * @brief Every control the small-controls screen reads from or writes to.
 *
 * @details Copies share one state: the demo makes one and every listener captures a copy, so a control set
 * through one copy is seen through all of them. Not synchronized; touched only on the UI thread.
 */
class SmallControlsParts final : public DefaultObject {
public:
   /** @brief Makes the parts with no controls yet. */
   SmallControlsParts();

   /** @brief Makes the null-state parts. */
   SmallControlsParts(snull);

   /** @brief Releases this handle; the shared state goes with the last one. */
   ~SmallControlsParts() override;

   /** @brief Whether this is the null-state parts. */
   sbool isNull() const override;

   /** @brief The search field. */
   SafePointer<SearchField> getSearch() const;

   /** @brief Sets the search field. */
   void setSearch(SafePointer<SearchField> value);

   /** @brief The switch that filters as the reader types. */
   SafePointer<Switch> getLive() const;

   /** @brief Sets the switch that filters as the reader types. */
   void setLive(SafePointer<Switch> value);

   /** @brief The switch that offers a clear mark. */
   SafePointer<Switch> getClearable() const;

   /** @brief Sets the switch that offers a clear mark. */
   void setClearable(SafePointer<Switch> value);

   /** @brief The spinner shown while a search runs. */
   SafePointer<Spinner> getSpinner() const;

   /** @brief Sets the spinner shown while a search runs. */
   void setSpinner(SafePointer<Spinner> value);

   /** @brief The line that says how the search went. */
   SafePointer<Label> getProgress() const;

   /** @brief Sets the line that says how the search went. */
   void setProgress(SafePointer<Label> value);

   /** @brief The calculator's answer. */
   SafePointer<Label> getSummary() const;

   /** @brief Sets the calculator's answer. */
   void setSummary(SafePointer<Label> value);

   /** @brief The column the matches are listed in. */
   SafePointer<Column> getResults() const;

   /** @brief Sets the column the matches are listed in. */
   void setResults(SafePointer<Column> value);

   /** @brief The number of machines. */
   SafePointer<NumericField> getMachines() const;

   /** @brief Sets the number of machines. */
   void setMachines(SafePointer<NumericField> value);

   /** @brief The rate per machine. */
   SafePointer<NumericField> getRate() const;

   /** @brief Sets the rate per machine. */
   void setRate(SafePointer<NumericField> value);

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_SMALLCONTROLSPARTS_HPP
