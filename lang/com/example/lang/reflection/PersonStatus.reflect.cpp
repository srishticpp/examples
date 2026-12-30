/*
 * Reflection metadata registration for the PersonStatus sample enum.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/PersonStatus.hpp"

#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::lang::reflection::PersonStatus;

// DISABLED is registered under the name "disabled" to show that a reflected
// constant's name need not be its C++ spelling.
SR_ENUM(PersonStatus,
   SR_ENUM_VALUE(ACTIVE,
      SA_Description("Enabled sample status")
   ),
   SR_ENUM_VALUE_NAMED(DISABLED, "disabled",
      SA_Description("Disabled sample status")
   )
);
