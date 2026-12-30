/*
 * Reflection metadata registration for the Person sample.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Person.hpp"
#include "com/example/lang/reflection/PersonStatus.hpp"

#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::lang::reflection::Person;

// Properties are registered through their getter/setter pairs, so reflection
// reads and writes the private Data holder without exposing a field. The
// SA_NotNull/SA_Length/SA_Range constraints only describe the values here;
// the validate module's Validator is what enforces them.
SR_CLASS(Person,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Sample object used by the reflection guide"),
      SA_Since("SCPP1.0")
   ),
   SR_PROPERTY(getAliases, setAliases,
      SA_Description("Alternate display names")
   ),
   SR_PROPERTY(getId, setId,
      SA_Description("Stable record id"),
      SA_NotNull()
   ),
   SR_PROPERTY(getFullName, setFullName,
      SA_Description("Human-readable name"),
      SA_NotNull(),
      SA_Length(1, 80)
   ),
   SR_PROPERTY(getAge, setAge,
      SA_Range(0, 150)
   ),
   SR_PROPERTY(getStatus, setStatus,
      SA_Description("Lifecycle status")
   ),
   SR_METHOD(describe,
      SA_Return("Display label")
   ),
   SR_METHOD(addYears,
      SA_Description("Adds years to the current age")
   ),
   SR_CONSTRUCTOR(),
   SR_CONSTRUCTOR((String, String, sint),
      SA_Param(0, "id"),
      SA_Param(1, "fullName"),
      SA_Param(2, "age")
   )
);
