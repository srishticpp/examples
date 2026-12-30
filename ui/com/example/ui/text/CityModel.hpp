// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: the table model behind InputValidationDemo's editable table --
// a few cities, each with a share that a cell editor judges and a phone that
// a cell editor masks.
#pragma once

#ifndef COM_EXAMPLE_UI_TEXT_CITYMODEL_HPP
#define COM_EXAMPLE_UI_TEXT_CITYMODEL_HPP

#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/TableModel.hpp"

namespace com::example::ui::text {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/**
 * @brief A few rows for the table: a name, a share that is judged, a phone that is masked.
 *
 * Copies share one set of rows, the way every Srishti handle does.
 */
class CityModel final : public TableModel<String> {
public:
   /// @brief Creates the model with its three sample cities.
   CityModel();

   /// @brief Creates the null-state model.
   CityModel(snull);

   /// @brief Releases this handle's share of the rows.
   ~CityModel() override = default;

   /// @brief The number of cities.
   sint rowCount() const override;

   /// @brief Always three: city, share, phone.
   sint columnCount() const override;

   /// @brief The heading of @p column.
   String columnName(sint column) const override;

   /// @brief The text in one cell.
   String get(sint row, sint column) const override;

   /// @brief Takes a value the editor already judged acceptable.
   sbool put(sint row, sint column, const String& text);

   /// @brief True for the null-state model.
   sbool isNull() const override;

   /// @brief True when @p other shares this model's rows.
   sbool equals(const Object& other) const override;

   /// @brief The identity hash of the shared rows.
   HashCode hashCode() const override;

   /// @brief The class name, or the null string for the null-state model.
   String toString() const override;

private:
   struct Data {
      DynamicArray<String> dNames;
      DynamicArray<String> dShares;
      DynamicArray<String> dPhones;
   };
   SafePointer<Data> mData;

   void add(const String& name, const String& share, const String& phone);
};
} // namespace com::example::ui::text

#endif // COM_EXAMPLE_UI_TEXT_CITYMODEL_HPP
