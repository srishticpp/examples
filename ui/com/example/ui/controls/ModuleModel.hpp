// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the table model behind TableColumnsDemo -- twelve modules a reader can sort, edit, add to and rearrange.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_MODULEMODEL_HPP
#define COM_EXAMPLE_UI_CONTROLS_MODULEMODEL_HPP

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui;
using namespace com::srishticpp::ui::control;
using namespace com::srishticpp::ui::event;
using namespace com::srishticpp::ui::geometry;
using namespace com::srishticpp::ui::layout;
/// @endcond

/** @brief A module's name, its test count, its state, and when it last ran. */
class ModuleModel final : public TableModel<String> {
public:
   /// Makes the twelve modules the demo starts with, in their own order.
   ModuleModel();

   /// Makes the null-state model.
   ModuleModel(snull);

   ~ModuleModel() override = default;

   /** @brief The states a module can be in, worst first, as the State column sorts them. */
   static Array<String> states();

   /// The rows the table shows: the records the reader has left.
   sint rowCount() const override;

   /// Seven: module, tests, state, last run, owner, shipped and coverage.
   sint columnCount() const override;

   /// The heading of @p column.
   String columnName(sint column) const override;

   /** @brief Makes a new, empty record at @p at, as an insert asks. */
   sbool insert(sint at);

   /** @brief Takes a record away, as a delete asks. */
   sbool remove(sint at);

   /** @brief Moves one record in front of another, as a carried row asks. */
   sbool move(sint from, sint before);

   /** @brief Takes an edited owner, unless it is nothing, which is not a name. */
   sbool setOwner(sint row, const String& value);

   /**
    * @brief Takes an edited value in any of the text columns.
    * @details The owner keeps its own rule. Tests must be a whole number;
    *          the state one of the four; the rest are taken as typed.
    */
   sbool set(sint row, sint column, const String& value);

   /// The text of one cell, an edit taking the place of the value the module came with.
   String get(sint row, sint column) const override;

   /// Whether @p other is a handle to this same model.
   sbool equals(const Object& other) const override;

   /// The hash of the shared model, or zero for the null state.
   HashCode hashCode() const override;

   /// Whether this is the null-state model.
   sbool isNull() const override;

   /// "ModuleModel", or the null text for the null state.
   String toString() const override;

private:
   struct Data {
      DynamicArray<String> dOwners;
      DynamicArray<sint>   dOrder;
      /// The next number a record made by the reader is given.
      sint                 dNext = 12_si;
      /// Edited values for the four text columns, four per record, and
      /// which of them were edited: an edit to nothing is still an edit.
      DynamicArray<String> dEdits;
      DynamicArray<sbool>  dEdited;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_MODULEMODEL_HPP
