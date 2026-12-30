/*
 * Immutable value type ObjectDemo compares by content.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_BASICS_POINT_HPP
#define COM_EXAMPLE_LANG_BASICS_POINT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/HashCode.hpp"
#include "com/srishticpp/lang/Object.hpp"
#include "com/srishticpp/lang/SafePointer.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::basics {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A tiny immutable value type: two points are equal when their
 * coordinates match.
 *
 * It overrides equals(), hashCode() and toString() exactly as a Java value
 * class would. The coordinates live in a private Data holder that copies
 * share; a point never changes after construction, so sharing is safe.
 *
 * @since SCPP1.0
 */
class Point : public DefaultObject {
public:

   /**
    * @brief Creates a point.
    *
    * @param x the horizontal coordinate
    * @param y the vertical coordinate
    */
   Point(sint x, sint y);

   /**
    * @brief Releases this handle; the shared state goes with the last handle.
    */
   ~Point() override;

   /**
    * @brief Returns the horizontal coordinate.
    *
    * @return the horizontal coordinate
    */
   sint getX() const;

   /**
    * @brief Returns the vertical coordinate.
    *
    * @return the vertical coordinate
    */
   sint getY() const;

   /**
    * @brief Compares coordinates.
    *
    * @param other the object to compare with
    * @return true when other is a Point with the same coordinates
    */
   sbool equals(const Object& other) const override;

   /**
    * @brief Returns a hash of both coordinates, equal for equal points.
    *
    * @return the hash code
    */
   HashCode hashCode() const override;

   /**
    * @brief Returns the point as text.
    *
    * @return "Point(x, y)"
    */
   String toString() const override;

private:
   struct Data;

   SafePointer<Data> mData;
};
} // namespace com::example::lang::basics

#endif // COM_EXAMPLE_LANG_BASICS_POINT_HPP
