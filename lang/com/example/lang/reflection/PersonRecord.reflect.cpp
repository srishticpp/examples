/*
 * Reflection metadata for the AnnotationsDemo sample type.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/lang/reflection/PersonRecord.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"

using com::example::lang::reflection::PersonRecord;

// Annotations are a name plus key/value attributes, attached here and read
// back at runtime the way an ORM or serializer would.
SR_CLASS(PersonRecord,
   SR_CLASS_ANNOTATIONS(
      SA_Annotation("entity",
         SA_Attribute("table", "PERSON"),
         SA_Attribute("schema", "PUBLIC")
      )
   ),
   SR_FIELD(name,
      SA_Annotation("json",
         SA_Attribute("name", "full_name"))));
