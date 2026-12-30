// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

/*
 * Filename: CustomerDirectory.hpp
 * Project: Srishti Java-Style C++ Framework examples
 * Description: The customer management example's model: every customer, as a table whose every cell is the record.
 */
#pragma once
#ifndef COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERDIRECTORY_HPP
#define COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERDIRECTORY_HPP

#include "com/example/uimarkup/customers/Customer.hpp"
#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/ui/control/AbstractTableModel.hpp"

namespace com::example::uimarkup::customers {
/// @cond INTERNAL
using com::srishticpp::ui::control::AbstractTableModel;
/// @endcond

/**
 * Every customer, in the order they were added, as a table model. Each cell of a row answers the row's `Customer`,
 * so each column's cell template binds the field it shows (`${item.email}`) and a change to a field reaches its cell
 * through the binding rather than through the model. The model fires one precise event for each insertion and
 * removal, and `changed()` announces a row whose fields changed, so the sort-and-filter proxy above it places the row
 * again. Changed on the UI thread only, and shared through `SafePointer`.
 */
class CustomerDirectory final : public AbstractTableModel<Customer> {
public:
   /// The columns, in the order the view declares them.
   static constexpr sint NAME_COLUMN    = 0_si;
   static constexpr sint EMAIL_COLUMN   = 1_si;
   static constexpr sint CITY_COLUMN    = 2_si;
   static constexpr sint STATUS_COLUMN  = 3_si;
   static constexpr sint ACTIONS_COLUMN = 4_si;
   static constexpr sint COLUMN_COUNT   = 5_si;

   CustomerDirectory();

   sint rowCount() const override;

   sint columnCount() const override;

   String columnName(sint column) const override;

   Customer get(sint row, sint column) const override;

   /// The customer at @p row.
   Customer customerAt(sint row) const;

   /// Where @p customer is, by record; -1 when it is not here.
   sint indexOf(const Customer& customer) const;

   /// Puts @p customer at @p row, moving the rows from there down by one.
   void insert(sint row, const Customer& customer);

   /// Adds @p customer after the last row, and answers where.
   sint add(const Customer& customer);

   /// Takes out the customer at @p row, and answers it.
   Customer removeAt(sint row);

   /// Announces that the fields of the customer at @p row changed.
   void changed(sint row);

   /// Announces that every row changed: what a column shows depends on the language, which did.
   void changedAll();

   /// The example's customers, in a new directory.
   static SafePointer<CustomerDirectory> sample();

   /// A directory is one object, held through SafePointer: equal only to itself.
   sbool equals(const Object& other) const override;

   /// The directory's identity hash; HashCode::ZERO for a null-state directory.
   HashCode hashCode() const override;

   /// True when the directory holds no rows storage.
   sbool isNull() const override;

   /// "CustomerDirectory" and its row count.
   String toString() const override;

   /// The directory's identity is its rows storage.
   ObjectIdentity objectIdentity() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::uimarkup::customers

#endif // COM_EXAMPLE_UIMARKUP_CUSTOMERS_CUSTOMERDIRECTORY_HPP
