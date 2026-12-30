/*
 * Sample type whose fields FieldAccessDemo reads and writes.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_STUDENT_HPP
#define COM_EXAMPLE_LANG_REFLECTION_STUDENT_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::reflection {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A reflectable type with two fields for FieldAccessDemo.
 *
 * Its state is public fields rather than the usual private Data holder
 * because SR_FIELD registers data members, which is what this demo reflects
 * over; a class whose state is private registers getter/setter pairs with
 * SR_PROPERTY instead (see Person).
 *
 * @since SCPP1.0
 */
class Student : public DefaultObject {
public:
   /// The student's name.
   String name; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)
   /// The student's age in years.
   sint age = 0_si; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_STUDENT_HPP
