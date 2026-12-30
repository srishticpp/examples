/*
 * Sample type whose methods MethodInvokeDemo invokes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_ASSISTANT_HPP
#define COM_EXAMPLE_LANG_REFLECTION_ASSISTANT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::reflection {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A reflectable type with a no-argument and a two-argument method, and
 * an overloaded one, which MethodInvokeDemo calls through reflection.
 *
 * Its state is public fields rather than the usual private Data holder
 * because SR_FIELD registers data members, which is what this demo reflects
 * over; a class whose state is private registers getter/setter pairs with
 * SR_PROPERTY instead (see Person).
 *
 * @since SCPP1.0
 */
class Assistant : public DefaultObject {
public:
   /// The assistant's name.
   String name; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)

   /**
    * @brief Returns a one-line greeting naming this assistant.
    *
    * @return "Hi, I am " followed by the name
    */
   String greeting() const;

   /**
    * @brief Adds two numbers.
    *
    * @param a the first addend
    * @param b the second addend
    * @return a + b
    */
   sint add(sint a, sint b) const;

   /**
    * @brief Greets a visitor by name.
    *
    * @param visitor who to greet
    * @return "Hello, " followed by the visitor, from this assistant
    */
   String greet(const String& visitor) const;

   /**
    * @brief Greets a visitor, repeating the name.
    *
    * @param visitor who to greet
    * @param times how many times to say the name
    * @return "Hello," followed by the visitor @p times times
    */
   String greet(const String& visitor, sint times) const;
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_ASSISTANT_HPP
