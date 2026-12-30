/*
 * Sample type AnnotationsDemo reads annotations from.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#pragma once

#ifndef COM_EXAMPLE_LANG_REFLECTION_PERSONRECORD_HPP
#define COM_EXAMPLE_LANG_REFLECTION_PERSONRECORD_HPP

#include "com/srishticpp/lang/DefaultObject.hpp"
#include "com/srishticpp/lang/String.hpp"
#include "com/srishticpp/lang/Types.hpp"

namespace com::example::lang::reflection {

/// @cond INTERNAL
using namespace ::com::srishticpp::lang;
/// @endcond

/**
 * @brief A reflectable type carrying a class-level "entity" annotation and a
 * field-level "json" annotation, which AnnotationsDemo reads back.
 *
 * Its state is public fields rather than the usual private Data holder
 * because SR_FIELD registers data members, which is what this demo reflects
 * over; a class whose state is private registers getter/setter pairs with
 * SR_PROPERTY instead (see Person).
 *
 * @since SCPP1.0
 */
class PersonRecord : public DefaultObject {
public:
   /// The person's name, annotated with the JSON name it maps to.
   String name; // srishti-validation-ignore SC202 (SR_FIELD publishes the identifier)
};
} // namespace com::example::lang::reflection

#endif // COM_EXAMPLE_LANG_REFLECTION_PERSONRECORD_HPP
