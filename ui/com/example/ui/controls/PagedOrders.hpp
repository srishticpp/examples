// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI: a table model ControlsPlayground loads fifty orders at a time, as the reader scrolls to its end.
#pragma once

#ifndef COM_EXAMPLE_UI_CONTROLS_PAGEDORDERS_HPP
#define COM_EXAMPLE_UI_CONTROLS_PAGEDORDERS_HPP

#include "com/example/ui/controls/Log.hpp"
#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/ui/Ui.hpp"

namespace com::example::ui::controls {

/// @cond INTERNAL
using namespace com::srishticpp::lang;
using namespace com::srishticpp::ui::control;
/// @endcond

/** @brief Orders served fifty rows at a time, up to a thousand. */
class PagedOrders final : public AbstractTableModel<String>, public DefaultObject {
public:
   /// Makes an empty table that notes each page it loads in @p log.
   explicit PagedOrders(Log log);

   /// The orders loaded so far.
   sint rowCount() const override;

   /// Three: order, customer and total.
   sint columnCount() const override;

   /// The heading of @p column.
   String columnName(sint column) const override;

   /// The text of one cell, made up from the row number.
   String get(sint row, sint column) const override;

   /// Whether fewer than a thousand orders are loaded.
   sbool canFetchMore() const override;

   /// Loads the next fifty orders and announces them.
   void fetchMore() override;

private:
   struct Data {
      Log  dLog{ null };
      sint dRows = 0_si;
   };
   SafePointer<Data> mData;
};
} // namespace com::example::ui::controls

#endif // COM_EXAMPLE_UI_CONTROLS_PAGEDORDERS_HPP
