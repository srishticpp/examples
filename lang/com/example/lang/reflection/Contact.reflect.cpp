/*
 * Reflection metadata for the ConstructorDemo sample type.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Contact.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"

using com::example::lang::reflection::Contact;

// SR_CONSTRUCTOR() registers the default constructor; the second entry
// registers (String, sint) and names its parameters.
SR_CLASS(Contact,
   SR_FIELD(name),
   SR_FIELD(age),
   SR_CONSTRUCTOR(),
   SR_CONSTRUCTOR((String, sint),
      SA_Param(0, "name"),
      SA_Param(1, "age")));
