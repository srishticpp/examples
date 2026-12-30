/*
 * The playground's staff as a table model the table edits and reorders, firing every change.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_MODELVIEW_STAFFTABLE_HPP
#define COM_EXAMPLE_MODELVIEW_STAFFTABLE_HPP

#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/ui/control/AbstractTableModel.hpp"

namespace com::example::modelview {
/// @cond INTERNAL
using namespace com::srishticpp::lang;
using com::srishticpp::ui::control::AbstractTableModel;
/// @endcond

/**
 * @brief The playground's staff as a table: name, team, role, progress and on site.
 *
 * @details Changed only through put() and move(), each of which fires the
 * change after making it, as an `AbstractTableModel` does: the table follows,
 * keeping its selection on the records, and the playground's event log shows
 * what was fired. Copies share the rows.
 *
 * @par Usage
 * @code
 *   SafePointer<StaffTable> staff = SafePointer<StaffTable>::create();
 *   staff->put(0_si, 2_si, "Architect"_s);   // fires CHANGED for row 0, column 2
 *   staff->move(0_si, 3_si);                 // the first record in front of the fourth; fires MOVED
 * @endcode
 *
 * @since SCPP1.0
 */
class StaffTable final : public AbstractTableModel<String> {
public:

   /**
    * @brief Makes the table of the sample staff.
    * @par Usage
    * @code
    *   StaffTable().rowCount();   // 12
    * @endcode
    */
   StaffTable();

   /**
    * @brief Makes the null-state table.
    * @par Usage
    * @code
    *   StaffTable(null).isNull();   // true
    * @endcode
    */
   StaffTable(snull);

   /** @brief Destroys the table. */
   ~StaffTable() override = default;

   /**
    * @brief How many people the table holds.
    * @return The row count.
    * @par Usage
    * @code
    *   staff.rowCount();   // 12
    * @endcode
    */
   sint rowCount() const override;

   /**
    * @brief How many columns: name, team, role, progress and on site.
    * @return Five.
    * @par Usage
    * @code
    *   staff.columnCount();   // 5
    * @endcode
    */
   sint columnCount() const override;

   /**
    * @brief The heading of column @p column.
    * @param column The column.
    * @return Its name.
    * @par Usage
    * @code
    *   staff.columnName(3_si);   // "Progress"
    * @endcode
    */
   String columnName(sint column) const override;

   /**
    * @brief What row @p row holds in column @p column.
    * @param row The row.
    * @param column The column.
    * @return The value.
    * @par Usage
    * @code
    *   staff.get(0_si, 0_si);   // "Ada Lovelace"
    * @endcode
    */
   String get(sint row, sint column) const override;

   /**
    * @brief Writes @p value into row @p row, column @p column, and fires CHANGED for it.
    * @param row The row.
    * @param column The column.
    * @param value The new value.
    * @return `true`, or `false` for an empty name, which a person may not have.
    * @par Usage
    * @code
    *   staff.put(0_si, 2_si, "Architect"_s);   // true
    * @endcode
    */
   sbool put(sint row, sint column, const String& value);

   /**
    * @brief Puts the record at @p from in front of the one at @p before, and fires MOVED.
    * @param from The record to move.
    * @param before The record it goes in front of, counted before the move; `rowCount()` for the end.
    * @return `true`.
    * @par Usage
    * @code
    *   staff.move(0_si, 12_si);   // the first record last
    * @endcode
    */
   sbool move(sint from, sint before);

   /**
    * @brief Whether @p other is a handle on the same rows.
    * @param other The object to compare.
    * @return `true` for the same table.
    * @par Usage
    * @code
    *   staff.equals(staff);   // true
    * @endcode
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief The table's identity as a hash; `HashCode::ZERO` for the null-state table.
    * @return The hash.
    * @par Usage
    * @code
    *   staff.hashCode();
    * @endcode
    */
   HashCode hashCode() const override;

   /**
    * @brief Whether this is the null-state table.
    * @return `true` for `StaffTable(null)`.
    * @par Usage
    * @code
    *   StaffTable(null).isNull();   // true
    * @endcode
    */
   sbool isNull() const override;

   /**
    * @brief How many people, for a log.
    * @return For example `StaffTable[rows=12]`; `"null"` for the null-state table.
    * @par Usage
    * @code
    *   StaffTable().toString();   // "StaffTable[rows=12]"
    * @endcode
    */
   String toString() const override;

private:
   struct Data;
   SafePointer<Data> mData;
};
} // namespace com::example::modelview

#endif
