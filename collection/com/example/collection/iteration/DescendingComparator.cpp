/*
 * Comparator SortingDemo sorts Integers with, largest first.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/collection/iteration/DescendingComparator.hpp"

namespace com::example::collection::iteration {

sint DescendingComparator::compare(const Integer& a, const Integer& b) const {
   return(b.compareTo(a));
}

sbool DescendingComparator::equals(const Object& other) const {
   return(this == &other);
}

HashCode DescendingComparator::hashCode() const {
   return(HashCode::of("DescendingComparator"_s));
}

sbool DescendingComparator::isNull() const {
   return(false);
}

String DescendingComparator::toString() const {
   return("DescendingComparator"_s);
}
} // namespace com::example::collection::iteration
