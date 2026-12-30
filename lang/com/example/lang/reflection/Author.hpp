/*
 * Sample type whose metadata MetadataDemo lists.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_AUTHOR_HPP
#define COM_EXAMPLE_LANG_REFLECTION_AUTHOR_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::reflection {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A small reflectable type for MetadataDemo: two fields and a method.
 *
 * A reflectable class extends DefaultObject so it carries the Object identity
 * (equals/hashCode/getClass) the reflection registry relies on.
 * Its state is public fields rather than the usual private Data holder
 * because SR_FIELD registers data members, which is what this demo reflects
 * over; a class whose state is private registers getter/setter pairs with
 * SR_PROPERTY instead (see Person).
 *
 * @since SCPP1.0
 */
class Author : public DefaultObject {
public:
   /// The author's name.
   String name; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)
   /// The author's age in years.
   sint age = 0_si; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)

   /**
    * @brief Returns a one-line greeting naming this author.
    *
    * @return "Hi, I am " followed by the name
    */
   String greeting() const;
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_AUTHOR_HPP
