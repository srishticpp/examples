/*
 * JSON mapping for the UserRequest DTO.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

#include "com/example/httpserver/minimal/request/UserRequest.hpp"

#include "com/srishticpp/json/JsonAnnotations.hpp"
#include "com/srishticpp/lang/reflect/Annotations.hpp"
#include "com/srishticpp/lang/reflect/Reflection.hpp"

using com::example::httpserver::minimal::request::UserRequest;
using com::srishticpp::lang::String;

SR_CLASS(UserRequest,
   SR_CLASS_ANNOTATIONS(
      SA_Description("Request body for creating or updating a user")
   ),
   SR_PROPERTY(getName, setName,
      SA_JsonProperty("name"),
      SA_JsonPropertyIndex(0)
   ),
   SR_PROPERTY(getRole, setRole,
      SA_JsonProperty("role"),
      SA_JsonPropertyIndex(1)
   )
   // No SR_CONSTRUCTOR: JsonMapper deserializes via the no-arg constructor and
   // property setters, so a partial body (e.g. PATCH with only "role") is
   // accepted -- absent fields stay empty.
);
