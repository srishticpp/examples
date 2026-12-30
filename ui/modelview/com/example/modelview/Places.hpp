/*
 * The Proxies tab's source model: places with their country and people, changed a row at a time.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_PLACES_HPP
#define COM_EXAMPLE_MODELVIEW_PLACES_HPP

#include "com/srishticpp/lang/HashCode.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/AbstractTableModel.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::AbstractTableModel;
/// @endcond

/**
 * @brief Places with their country and people, changed a row at a time and told of.
 *
 * @details Three columns -- Place, Country, People -- every one a `String`. Each change fires the one precise
 * event that describes it through `AbstractTableModel`, which is what the proxies over it follow. Copies of a
 * handle share one table; equality is identity of that table. Used on the UI thread only.
 *
 * @par Usage
 * @code
 *   SafePointer<Places> cities = SafePointer<Places>::create();
 *   cities->add("Lisbon"_s, "Portugal"_s, "545,000"_s);   // fires rows inserted
 * @endcode
 *
 * @since SCPP1.0
 */
class Places final : public AbstractTableModel<String> {
public:

   /// An empty table.
   Places();

   /// The null-state table.
   explicit Places(snull);

   ~Places() override;

   /// The number of places.
   sint rowCount() const override;

   /// Three: Place, Country and People.
   sint columnCount() const override;

   /// The heading of @p column.
   String columnName(sint column) const override;

   /// The text at @p row and @p column.
   String get(sint row, sint column) const override;

   /**
    * @brief Adds a row at the end and says so.
    * @param place The place's name.
    * @param country Its country.
    * @param people How many live there, as text.
    */
   void add(const String& place, const String& country, const String& people);

   /// Takes the last row out and says so; does nothing when there is none.
   void removeLast();

   /// The first row carried to the end, told of as one move.
   void rotate();

   /// Whether @p other is a handle onto the same table.
   sbool equals(const Object& other) const override;

   /// The table's identity hash, or `HashCode::ZERO` for the null state.
   HashCode hashCode() const override;

   /// Whether this is the null-state table.
   sbool isNull() const override;

   /// `Places[rows=n]`.
   String toString() const override;

private:
   /// The rows, each three strings.
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::modelview

#endif // COM_EXAMPLE_MODELVIEW_PLACES_HPP
