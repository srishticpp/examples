/*
 * Reflection registration for the XML mapper guide access-code converter.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/xml/mapper/AccessCodeConverter.hpp"

#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::xml::mapper::AccessCodeConverter;

// Registered so SA_XmlSerialize / SA_XmlDeserialize in Person.reflect.cpp can
// name the converter and XmlMapper can construct it.
SR_CLASS(AccessCodeConverter);
