/*
 * Reflection metadata for the FieldAccessDemo sample type.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Student.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::lang::reflection::Student;

SR_CLASS(Student,
   SR_FIELD(name),
   SR_FIELD(age));
