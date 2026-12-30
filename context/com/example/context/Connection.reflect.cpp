/*
 * Reflection registration for Connection.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/context/Connection.hpp"

#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::context::Connection;

// The no-argument constructor is registered so the container can build the bean.
SR_CLASS(Connection,
   SR_CONSTRUCTOR());
