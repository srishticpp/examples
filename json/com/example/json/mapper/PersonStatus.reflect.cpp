/*
 * JSON mapper sample status enum reflection metadata.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/json/mapper/PersonStatus.hpp"

#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::json::mapper::PersonStatus;

SR_ENUM(PersonStatus,
   SR_ENUM_VALUE(ACTIVE,
      SA_Description("Enabled user status")
   ),
   SR_ENUM_VALUE(DISABLED,
      SA_Description("Disabled user status")
   )
);
