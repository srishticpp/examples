/*
 * Reflection metadata for the MethodInvokeDemo sample type.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Assistant.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::lang::reflection::Assistant;

using com::srishticpp::lang::sint;
using com::srishticpp::lang::String;

// greet is overloaded: each overload is registered on its own, chosen by its parameter types as declared.
SR_CLASS(Assistant,
   SR_FIELD(name),
   SR_METHOD(greeting),
   SR_METHOD(add),
   SR_METHOD(greet, (const String&)),
   SR_METHOD(greet, (const String&, sint)));
