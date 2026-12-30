/*
 * Reflection metadata for the MetadataDemo sample type.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/Author.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::lang::reflection::Author;

// One SR_CLASS block lists the members; the metadata is built on first use.
SR_CLASS(Author,
   SR_FIELD(name),
   SR_FIELD(age),
   SR_METHOD(greeting));
