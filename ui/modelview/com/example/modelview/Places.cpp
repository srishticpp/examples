/*
 * The Proxies tab's source model: places with their country and people, changed a row at a time.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/modelview/Places.hpp"

#include "com/srishticpp/lang/Array.hpp"
#include "com/srishticpp/lang/DynamicArray.hpp"
#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::modelview {
struct Places::Data {
   DynamicArray<Array<String> > dRows;
};

Places::Places() : mData(SafePointer<Data>::create()) {
}

Places::Places(snull) : Object(null), mData(null) {
}

Places::~Places() = default;

sint Places::rowCount() const {
   return(mData->dRows.size());
}

sint Places::columnCount() const {
   return(3_si);
}

String Places::columnName(sint column) const {
   return(column == 0_si ? "Place"_s : column == 1_si ? "Country"_s : "People"_s);
}

String Places::get(sint row, sint column) const {
   return(mData->dRows[row][column]);
}

void Places::add(const String& place, const String& country, const String& people) {
   mData->dRows.add(Array<String>::of(place, country, people));
   fireRowsInserted(mData->dRows.size() - 1_si, 1_si);
}

void Places::removeLast() {
   if (!mData->dRows.isEmpty()) {
      (void)mData->dRows.removeAt(mData->dRows.size() - 1_si);
      fireRowsRemoved(mData->dRows.size(), 1_si);
   }
}

void Places::rotate() {
   if (mData->dRows.size() > 1_si) {
      mData->dRows.add(mData->dRows.removeAt(0_si));
      fireRowsMoved(0_si, 1_si, mData->dRows.size() - 1_si);
   }
}

sbool Places::equals(const Object& other) const {
   const Places *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.getPointer() == that->mData.getPointer());
}

HashCode Places::hashCode() const {
   return(isNull() ? HashCode::ZERO : mData.hashCode());
}

sbool Places::isNull() const {
   return(!mData);
}

String Places::toString() const {
   return(isNull() ? String::NULLSTR : String::format("Places[rows={}]"_s, mData->dRows.size()));
}
} // namespace com::example::modelview
