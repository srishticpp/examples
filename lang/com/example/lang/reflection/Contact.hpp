/*
 * Sample type ConstructorDemo builds reflectively.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_CONTACT_HPP
#define COM_EXAMPLE_LANG_REFLECTION_CONTACT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::reflection {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A reflectable type with a default and a two-argument constructor,
 * which ConstructorDemo invokes through reflection.
 *
 * Its state is public fields rather than the usual private Data holder
 * because SR_FIELD registers data members, which is what this demo reflects
 * over; a class whose state is private registers getter/setter pairs with
 * SR_PROPERTY instead (see Person).
 *
 * @since SCPP1.0
 */
class Contact : public DefaultObject {
public:
   /// The contact's name.
   String name; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)
   /// The contact's age in years.
   sint age = 0_si; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)

   /**
    * @brief Creates a contact with an empty name and age 0; kept so
    * Class::newInstance() has a default constructor to call.
    */
   Contact();

   /**
    * @brief Creates a contact with a name and an age.
    *
    * @param name the contact's name
    * @param age the contact's age in years
    */
   Contact(String name, sint age);
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_CONTACT_HPP
