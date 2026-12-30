/*
 * Reflection registration for Service.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/context/Repository.hpp"
#include "com/example/context/Service.hpp"

#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::context::Repository;
using com::example::context::Service;

// The constructor's parameter list is the dependency declaration the container reads.
SR_CLASS(Service,
   SR_CONSTRUCTOR((Repository),
      SA_Param(0, "repository")));
