/*
 * Config mapper guide deployment profile reflection metadata.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/config/mapper/DeploymentProfile.hpp"

#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::config::mapper::DeploymentProfile;

SR_ENUM(DeploymentProfile,
   SR_ENUM_VALUE(DEV,
      SA_Description("Developer workstation profile")
   ),
   SR_ENUM_VALUE(STAGE,
      SA_Description("Pre-production profile")
   ),
   SR_ENUM_VALUE(PROD,
      SA_Description("Production profile")
   )
);
