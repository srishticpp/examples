// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp

#include "com/example/modelview/StaffTable.hpp"

#include "com/example/modelview/SampleStaff.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::modelview {
struct StaffTable::Data {
   DynamicArray<Array<String> > dRows;
};

StaffTable::StaffTable() : mData(SafePointer<Data>::create()) {
   for (const Array<String>& row : SampleStaff::rows()) {
      mData->dRows.add(row.clone());
   }
}

StaffTable::StaffTable(snull) : Object(null), mData(null) {
}

sint StaffTable::rowCount() const {
   return(mData->dRows.size());
}

sint StaffTable::columnCount() const {
   (void)mData.get();
   return(5_si);
}

String StaffTable::columnName(sint column) const {
   (void)mData.get();
   const Array<String> names = Array<String>::of("Name"_s, "Team"_s, "Role"_s, "Progress"_s, "On site"_s);

   return(names[column]);
}

String StaffTable::get(sint row, sint column) const {
   return(mData->dRows[row][column]);
}

sbool StaffTable::put(sint row, sint column, const String& value) {
   requireChangeable();   // asked first, as a model must: refused before the change, never after it
   if (column == 0_si && value.trim().isEmpty()) {
      return(false);   // a person has a name
   }
   if (mData->dRows[row][column].equals(value)) {
      return(true);   // taken, and nothing changed: a model fires for a change, never for a value it already held
   }
   Array<String> values = mData->dRows[row].clone();

   values[column] = value;
   (void)mData->dRows.set(row, values);
   fireRowsChanged(row, 1_si, column);
   return(true);
}

sbool StaffTable::move(sint from, sint before) {
   requireChangeable();
   const sint          settled = before > from ? before - 1_si : before;
   const Array<String> moved   = mData->dRows[from];

   (void)mData->dRows.removeAt(from);
   mData->dRows.insert(settled, moved);
   if (settled != from) {
      fireRowsMoved(from, 1_si, settled);
   }
   return(true);
}

sbool StaffTable::equals(const Object& other) const {
   const StaffTable *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.getPointer() == that->mData.getPointer());
}

HashCode StaffTable::hashCode() const {
   return(isNull() ? HashCode::ZERO : HashCode::of(reinterpret_cast<sulong>(mData.getPointer())));
}

sbool StaffTable::isNull() const {
   return(!mData);
}

String StaffTable::toString() const {
   return(isNull() ? String::NULLSTR : String::format("StaffTable[rows={}]"_s, mData->dRows.size()));
}
} // namespace com::example::modelview
