/*
 * Immutable value type ObjectDemo compares by content.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/basics/Point.hpp"
#include "com/srishticpp/lang/Objects.hpp"

namespace com::example::lang::basics {

struct Point::Data {
   sint dX { 0_si };
   sint dY { 0_si };
};

Point::Point(sint x, sint y)
   : mData(SafePointer<Data>::create()) {
   mData->dX = x;
   mData->dY = y;
}

Point::~Point() = default;

sint Point::getX() const {
   return(mData->dX);
}

sint Point::getY() const {
   return(mData->dY);
}

sbool Point::equals(const Object& other) const {
   const auto *p = Objects::getEqualsPointer(this, other);

   if (!p) {
      return(false);
   }
   return(getX() == p->getX() && getY() == p->getY());
}

HashCode Point::hashCode() const {
   return(HashCode::of(getX(), getY()));
}

String Point::toString() const {
   return(String::format("Point({}, {})"_s, getX(), getY()));
}
} // namespace com::example::lang::basics
