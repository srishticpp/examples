/*
 * Reflection registration for Repository.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/context/Repository.hpp"

#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::context::Repository;

// The no-argument constructor is registered so the container can build the bean.
SR_CLASS(Repository,
   SR_CONSTRUCTOR());
