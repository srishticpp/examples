/*
 * Comparator SortingDemo sorts Integers with, largest first.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_COLLECTION_ITERATION_DESCENDINGCOMPARATOR_HPP
#define COM_EXAMPLE_COLLECTION_ITERATION_DESCENDINGCOMPARATOR_HPP

#include "com/srishticpp/lang/Comparator.hpp"
#include "com/srishticpp/lang/HashCode.hpp"
#include "com/srishticpp/lang/Integer.hpp"
#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::collection::iteration {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A Comparator that orders Integers in descending order, the
 * counterpart of a java.util.Comparator passed to List.sort.
 *
 * Stateless: every instance orders the same way.
 *
 * @since SCPP1.0
 */
class DescendingComparator : public Comparator<Integer> {
public:

   /**
    * @brief Compares two Integers in reverse of their natural order.
    *
    * @param a the first value
    * @param b the second value
    * @return negative when a is larger than b, zero when equal, positive otherwise
    */
   sint compare(const Integer& a, const Integer& b) const override;

   /**
    * @brief Returns true only for this same instance.
    *
    * @param other the object to compare with
    * @return true when other is this comparator
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief Returns a hash derived from the class name.
    *
    * @return the hash code
    */
   HashCode hashCode() const override;

   /**
    * @brief A comparator is never in the null state.
    *
    * @return false
    */
   sbool isNull() const override;

   /**
    * @brief Returns the class name.
    *
    * @return "DescendingComparator"
    */
   String toString() const override;
};
} // namespace com::example::collection::iteration

#endif // COM_EXAMPLE_COLLECTION_ITERATION_DESCENDINGCOMPARATOR_HPP
