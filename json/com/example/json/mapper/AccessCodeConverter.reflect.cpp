/*
 * Reflection registration for the JSON mapper guide access-code converter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/json/mapper/AccessCodeConverter.hpp"

#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::json::mapper::AccessCodeConverter;

// Registered so SA_JsonSerializeProperty / SA_JsonDeserializeProperty in
// Person.reflect.cpp can name the converter and JsonMapper can construct it.
SR_CLASS(AccessCodeConverter);
