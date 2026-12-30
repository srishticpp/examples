// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// The out-of-line members of PagedOrders; PagedOrders.hpp says what it is for.
#include "com/example/ui/controls/PagedOrders.hpp"

namespace com::example::ui::controls {

PagedOrders::PagedOrders(Log log) : DefaultObject(), mData(SafePointer<Data>::create()) {
   mData->dLog = log;
}

sint PagedOrders::rowCount() const {
   return(mData->dRows);
}

sint PagedOrders::columnCount() const {
   return(3_si);
}

String PagedOrders::columnName(sint column) const {
   return(column == 0_si ? "Order"_s : column == 1_si ? "Customer"_s : "Total"_s);
}

String PagedOrders::get(sint row, sint column) const {
   return(column == 0_si ? String::format("#{}"_s, 10000_si + row) :
          column == 1_si ? String::format("Customer {}"_s, row % 37_si + 1_si) :
          String::format("{}.00"_s, (row * 17_si) % 400_si + 5_si));
}

sbool PagedOrders::canFetchMore() const {
   return(mData->dRows < 1000_si);
}

void PagedOrders::fetchMore() {
   const sint first = mData->dRows;

   mData->dRows += 50_si;
   fireRowsInserted(first, 50_si);
   mData->dLog.note(String::format("Table: fetched to {} rows"_s, mData->dRows));
}
} // namespace com::example::ui::controls
