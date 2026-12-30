// SPDX-License-Identifier: MIT
// Copyright (c) 2026 SrishtiCpp
//
// Srishti UI example: the million-row list model, whose rows exist only while they are read.
#include "com/example/ui/performance/MillionRows.hpp"

#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::ui::performance {

MillionRows::MillionRows() : mData(SafePointer<Data>::create()) {
}

MillionRows::MillionRows(snull) : Object(null), mData(null) {
}

sint MillionRows::size() const {
   return(1000000_si);
}

String MillionRows::get(sint index) const {
   return("Row "_s + String::valueOf(index));
}

sbool MillionRows::equals(const Object& other) const {
   const MillionRows *that = Objects::getEqualsPointer(this, other);

   return(that != null && mData.equals(that->mData));
}

HashCode MillionRows::hashCode() const {
   if (isNull()) {
      return(HashCode::ZERO);
   }
   return(mData.hashCode());
}

sbool MillionRows::isNull() const {
   return(!mData);
}

String MillionRows::toString() const {
   return(isNull() ? String::NULLSTR : "MillionRows"_s);
}
} // namespace com::example::ui::performance
